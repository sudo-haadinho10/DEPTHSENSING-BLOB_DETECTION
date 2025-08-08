#include "main.hpp"
#include "blobdetection.hpp"


std::string Depth_format_ext = ".png";
std::string filename = "depthmap_gpu4";

int main(void) {
	//Create a zed camera object
	//
	sl::Camera zed;

	//Set configuration parameters
	//
	sl::InitParameters init_params;
	init_params = Init_Parameters(init_params,0.6,1.0);

	//Open the camera
	//
	sl::ERROR_CODE err = zed.open(init_params);
	if(err!=sl::ERROR_CODE::SUCCESS) {
		printf("%s\n",toString(err).c_str());
		zed.close();
		return 1; //Quit in case of an error
	}

	//Set Runtime parameters after opening the camera
	//
	sl::RuntimeParameters runtime_parameters;

	//Prepare new image size to get half resolution images
	sl::Resolution image_size = zed.getCameraInformation().camera_configuration.resolution;
	int new_width = image_size.width/2;
	int new_height = image_size.height/2;

	sl::Resolution new_image_size(new_width,new_height);

	//To share datat between sl::Mat and cv::Mat , use slMat2cvMat()
	//Only the headers and pointer to the sl::MAT ARE COPIED, NOT THE DATA ITSELF
	//
	sl::Mat image_zed(new_width,new_height,sl::MAT_TYPE::U8_C4);
	cv::Mat image_ocv = slMat2cvMat(image_zed);

#ifndef HAVE_CUDA
	sl::Mat depth_image_zed(new_width,new_height,sl::MAT_TYPE::U8_C4);
	cv::Mat depth_image_ocv = slMat2cvMat(depth_image_zed);

#else
	printf("USING CUDA\n");
	sl::Mat depth_image_zed_gpu(new_width,new_height,sl::MAT_TYPE::U8_C4,sl::MEM::GPU);//alloc sl::Mat to store GPU depth image
	cv::cuda::GpuMat depth_image_ocv_gpu = slMat2cvMatGPU(depth_image_zed_gpu); //Create an opencv GPU reference of the sl::Mat
	cv::Mat depth_image_ocv; //cpu opencv Mat for display purposes
#endif
	//Mat point_cloud;

	//Loop until 'q' is pressed
	//
	char key = ' ';
	while(key!='q') {
		if (zed.grab(runtime_parameters) == sl::ERROR_CODE::SUCCESS) {

			//Retriecve the left image, depth image in half resolution
			//
			zed.retrieveImage(image_zed,sl::VIEW::LEFT,sl::MEM::CPU,new_image_size);
		}
#ifndef HAVE_CUDA
			//retriecve CPU
			//
			zed.retrieveImage(depth_image_zed,sl::VIEW::DEPTH,sl::MEM::CPU,new_image_size);
#else
			//retrieve GPU
			//
			zed.retrieveImage(depth_image_zed_gpu,sl::VIEW::DEPTH,sl::MEM::GPU,new_image_size);
#endif
			//cv::imshow("Image",image_ocv);

#ifdef HAVE_CUDA
			depth_image_ocv_gpu.download(depth_image_ocv);
#endif
			cv::imwrite("depth_opencv4.jpg",depth_image_ocv);
			//
			//
			sl::Mat original_depth_map_gpu;

			original_depth_map_gpu = saveDepth(zed,filename,Depth_format_ext);

//#ifdef HAVE_CUDA
//			int distance = CalculateDistance(depth_image_zed,
//			depth_image_zed_gpu.free();
//#endif
			//zed.close();

			cv::Mat image = cv::imread("depth_opencv4.jpg");
			
			//Set up blob detection parameters
			//
			cv::SimpleBlobDetector::Params params;

			params = Init_BlobParameters(params);

			//Create detector and detect blobs
			//
			cv::Ptr<cv::SimpleBlobDetector> detector = cv::SimpleBlobDetector::create(params);
			std::vector<cv::KeyPoint> keypoints;
			detector->detect(image,keypoints);

			//Draw the keypoints
			//
			cv::Mat output;
			cv::drawKeypoints(image,keypoints,output,cv::Scalar(0,0,255),
					cv::DrawMatchesFlags::DRAW_RICH_KEYPOINTS);
			cv::imwrite("blobimage5.jpg",output);

			printf("ORIGINAL DEPTH MAP WIDTH:%lu,HEIGHT:%lu\n",original_depth_map_gpu.getWidth(),original_depth_map_gpu.getHeight());
			printf("OUTPUT BLOB IMAGE HEIGHT:%d,WIDTH:%d\n",output.rows,output.cols);

			//Scaling factor
			//
			float scale_x = original_depth_map_gpu.getWidth()/(float)output.cols;
			float scale_y = original_depth_map_gpu.getHeight()/(float)output.rows;

			printf("scale x and scale y %f %f\n",scale_x,scale_y);

			for(uint32_t i=0;i<keypoints.size();i++) {
				printf("Centroid of blob:%u x:%f y:%f ",i,keypoints[i].pt.x,keypoints[i].pt.y);
				float distance = CalculateDistance(original_depth_map_gpu,keypoints[i].pt.x,keypoints[i].pt.y,scale_x,scale_y);
				printf("Distance form blob:%d is %fmm\n",i,distance);

			}
			depth_image_zed_gpu.free();
			zed.close();
			return 0;
	}
	//zed.close();
	//return 0;
}
