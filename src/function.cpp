#include "functions.hpp"

sl::InitParameters Init_Parameters(sl::InitParameters init_params,float minimum_distance,float maximum_distance ) {
	init_params.camera_resolution = sl::RESOLUTION::HD1080;
        init_params.depth_mode = sl::DEPTH_MODE::PERFORMANCE;
        init_params.coordinate_units = sl::UNIT::METER;
	init_params.depth_minimum_distance = minimum_distance;
	init_params.depth_maximum_distance = maximum_distance;

	return init_params;
}

cv::Mat slMat2cvMat(sl::Mat& input) {
	return cv::Mat(input.getHeight(),input.getWidth(),getOCVType(input.getDataType()),input.getPtr<sl::uchar1>(sl::MEM::CPU),input.getStepBytes(sl::MEM::CPU));
}


int getOCVType(sl::MAT_TYPE type) {

	int cv_type = -1;
	switch(type) 
		{
		case sl::MAT_TYPE::F32_C1: 
			cv_type = CV_32FC1; break;
		case sl::MAT_TYPE::F32_C2:
			cv_type = CV_32FC2; break;

		case sl::MAT_TYPE::F32_C3:
                        cv_type = CV_32FC3; break;
		case sl::MAT_TYPE::F32_C4:
                        cv_type = CV_32FC4; break;
		case sl::MAT_TYPE::U8_C1:
			cv_type = CV_8UC1; break;
		case sl::MAT_TYPE::U8_C2:
                	cv_type = CV_8UC2; break;

		case sl::MAT_TYPE::U8_C3:
                	cv_type = CV_8UC3; break;

		case sl::MAT_TYPE::U8_C4:
			cv_type = CV_8UC4; break;

		default: break;

		}
	return cv_type;
}

cv::cuda::GpuMat slMat2cvMatGPU(sl::Mat& input) {
	return cv::cuda::GpuMat(input.getHeight(),input.getWidth(),getOCVType(input.getDataType()),input.getPtr<sl::uchar1>(sl::MEM::GPU),input.getStepBytes(sl::MEM::GPU));
}

sl::Mat saveDepth(sl::Camera& zed,std::string filename,std::string Depth_format_ext) {
	std::cout << "Saving Depth Map" <<std::flush;

	sl::Mat depth;
	zed.retrieveMeasure(depth,sl::MEASURE::DEPTH);

	sl::convertUnit(depth,zed.getInitParameters().coordinate_units,sl::UNIT::MILLIMETER);
	auto state = depth.write((filename+Depth_format_ext).c_str());

	if(state == sl::ERROR_CODE::SUCCESS)
		std::cout << "Depth Map has been saved under " << filename << Depth_format_ext << std::endl;
	else
		std::cout << "Failed to save depth map... Please check that your permissions to write at this location (" << filename << ").Re-run the sample" <<std::endl;
	return depth;
}

float CalculateDistance(sl::Mat depth_map_image,float x,float y,float scale_x,float scale_y) {
	float depth_sum = 0.0f;
	const int windowSize = 5; //5x5 pixel window
	int validPoints = 0;


	int width = depth_map_image.getWidth();
	int height = depth_map_image.getHeight();

	printf("WIDTH:%d\n",width);
        printf("HEIGHT:%d\n",height);

	int cx = round(x*scale_x);
	int cy = round(y*scale_y);
	printf("x:%d\n",cx);
	printf("y:%d\n",cy);

	//Iterate through a samll windrow around the centre point(cx,cy)
	//
	for(int y=cy-windowSize/2;y<=cy+windowSize/2;y++) {
		for(int x=cx-windowSize/2;x<=cx+windowSize/2;x++) {

			//Boundry checks
			//
			if (x<0 || x>=width || y<0 || y>=height) {
				continue;
			}

			float current_depth_value = 0.0f;


			if(depth_map_image.getValue(x,y,&current_depth_value)==sl::ERROR_CODE::SUCCESS) {
				//printf("hello depthgetvalue succesful\n");
				if(std::isfinite(current_depth_value) && current_depth_value >0) {
					depth_sum+=current_depth_value;
					validPoints+=1;
				}

			}
		}
	}

	printf("depth sum %f\n",depth_sum);
	if(validPoints>0) {
		printf("ValidPoints %d\n",validPoints);
		return depth_sum/validPoints;
	}

	//depth_map_image.getValue(size_t(x),size_t(y),&depth_value);
	//return depth_value;
	return 0.0f;
}


