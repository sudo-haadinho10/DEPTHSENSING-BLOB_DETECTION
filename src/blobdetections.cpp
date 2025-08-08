#include "blobdetection.hpp"

cv::SimpleBlobDetector::Params Init_BlobParameters(cv::SimpleBlobDetector::Params params) 
{
	params.minThreshold = 180;
	params.maxThreshold = 256;
	
	params.filterByArea = true;
	params.minArea = 100;
	params.maxArea = 50000;    // Set a large enough value to not exclude large obstacles.


	params.filterByColor = true;
	params.blobColor = 255;

	params.filterByCircularity = false;
	params.filterByConvexity = false;
	params.filterByInertia = false;

	return params;
}
