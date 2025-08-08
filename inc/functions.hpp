#ifndef FUNCTIONS_H
#define FUNCTIONS_H


#include <sl/Camera.hpp>
#include <iostream>
#include <string>

#include <opencv2/opencv.hpp>

//function declarations
sl::InitParameters Init_Parameters(sl::InitParameters init_params,float minimum_distance,float maximum_distance);
int getOCVType(sl::MAT_TYPE type);
cv::Mat slMat2cvMat(sl::Mat& input);
cv::cuda::GpuMat slMat2cvMatGPU(sl::Mat& input);
sl::Mat saveDepth(sl::Camera& zed,std::string filename,std::string Depth_format_ext);
float CalculateDistance(sl::Mat depth_map_image,float x,float y,float scale_x,float scale_y);



#endif
