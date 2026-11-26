//
// Created by uni on 11/26/26.
//
#include "../constants.h"
#include "UndistortedWebcamPrinter.h"

UndistortedWebcamPrinter::UndistortedWebcamPrinter(const cv::VideoCapture &webcam) : WebcamPrinter(webcam) {
    const int frame_width = static_cast<int>(webcam.get(cv::CAP_PROP_FRAME_WIDTH));
    const int frame_height = static_cast<int>(webcam.get(cv::CAP_PROP_FRAME_HEIGHT));

    cv::initUndistortRectifyMap(camera_matrix, distortion_coefficients, cv::noArray(),
                                camera_matrix, cv::Size(frame_width, frame_height), CV_32FC1, undistort_map1,
                                undistort_map2);
}

void UndistortedWebcamPrinter::frame_post_processing(cv::Mat &distorted_frame) {
    cv::remap(distorted_frame, distorted_frame, undistort_map1, undistort_map2, cv::INTER_LINEAR);
}
