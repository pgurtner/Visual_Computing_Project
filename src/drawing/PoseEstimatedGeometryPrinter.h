//
// Created by uni on 11/23/26.
//

#ifndef VCPROJECT_POSEESTIMATEDGEOMETRYPRINTER_H
#define VCPROJECT_POSEESTIMATEDGEOMETRYPRINTER_H
#include "GeometryPrinter.h"
#include <opencv2/opencv.hpp>

#include "FeaturePrinter.h"
#include "FeatureMatcher.h"


class PoseEstimatedGeometryPrinter : public GeometryPrinter {
public:
    PoseEstimatedGeometryPrinter(int width, int height, const std::string &ref_img_path, const cv::Mat &cam_matrix,
                                 const cv::_InputOutputArray &dist_coeffs);

    int draw(float theta, const cv::Mat &input_frame) override;

    PoseEstimatedGeometryPrinter(const PoseEstimatedGeometryPrinter &) = delete;

    PoseEstimatedGeometryPrinter &operator=(const PoseEstimatedGeometryPrinter &) = delete;

    PoseEstimatedGeometryPrinter(PoseEstimatedGeometryPrinter &&) noexcept = default;

    PoseEstimatedGeometryPrinter &operator=(PoseEstimatedGeometryPrinter &&) noexcept = default;

protected:
    int compute_mvp(float theta, const cv::Mat &input_frame, glm::mat4 &mvp) override;

private:
    FeatureMatcher matcher;
    FeaturePrinter printer;
    glm::mat4 model;
};


#endif //VCPROJECT_POSEESTIMATEDGEOMETRYPRINTER_H
