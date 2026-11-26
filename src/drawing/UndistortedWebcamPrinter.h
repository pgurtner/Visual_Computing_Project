//
// Created by uni on 11/26/26.
//

#ifndef VCPROJECT_UNDISTORTEDWEBCAMPRINTER_H
#define VCPROJECT_UNDISTORTEDWEBCAMPRINTER_H
#include "WebcamPrinter.h"


class UndistortedWebcamPrinter : public WebcamPrinter {
public:
    explicit UndistortedWebcamPrinter(const cv::VideoCapture &webcam);

protected:
    void frame_post_processing(cv::Mat &frame) override;

private:
    cv::Mat undistort_map1, undistort_map2;
};


#endif //VCPROJECT_UNDISTORTEDWEBCAMPRINTER_H
