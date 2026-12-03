//
// Created by uni on 11/23/26.
//

#include "PoseEstimatedGeometryPrinter.h"
#include "FeaturePrinter.h"
#include <glm/gtc/matrix_transform.hpp>

#include "../constants.h"

PoseEstimatedGeometryPrinter::PoseEstimatedGeometryPrinter(const int width, const int height,
                                                           const std::string &ref_img_path, const cv::Mat &cam_matrix,
                                                           const cv::_InputOutputArray &
                                                           dist_coeffs) : GeometryPrinter(width, height),
                                                                          matcher(width, height, ref_img_path,
                                                                              cam_matrix, dist_coeffs),
                                                                          printer(width, height) {
}

int PoseEstimatedGeometryPrinter::draw(float theta, const cv::Mat &input_frame) {
    const int status = GeometryPrinter::draw(theta, input_frame);

    printer.draw(matcher.kps2, glm::vec4(0.0, 0.0, 0.0, 1.0));
    printer.draw(matcher.pts2, glm::vec4(1.0, 0.0, 0.0, 1.0));

    return status;
}

int PoseEstimatedGeometryPrinter::compute_mvp(const float theta, const cv::Mat &input_frame, glm::mat4 &mvp) {
    return matcher.compute_mvp(theta, input_frame, mvp);
}
