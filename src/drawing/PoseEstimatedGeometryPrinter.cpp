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
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(
                               physical_width / 2.0f,
                               physical_height / 2.0f,
                               // why also translate in z-direction?? -> cube geometry has origin in the middle of the cube not in a corner
                               -physical_width / 2.0f
                           ));

    model = glm::scale(model, glm::vec3(
                           physical_width / 2.0f,
                           physical_height / 2.0f,
                           physical_width / 2.0f
                       ));
}

int PoseEstimatedGeometryPrinter::draw(float theta, const cv::Mat &input_frame) {
    const int status = GeometryPrinter::draw(theta, input_frame);

    // printer.draw(matcher.kps2, glm::vec4(0.0, 0.0, 0.0, 1.0));
    // printer.draw(matcher.pts2, glm::vec4(1.0, 0.0, 0.0, 1.0));

    return status;
}

int PoseEstimatedGeometryPrinter::compute_mvp(const float theta, const cv::Mat &input_frame, glm::mat4 &mvp) {
    glm::mat4 vp;
    const int status = matcher.compute_mvp(theta, input_frame, vp);

    mvp = vp * model;

    return status;
}
