//
// Created by uni on 11/29/26.
//

#include "ModelPrinter.h"

ModelPrinter::ModelPrinter(const std::string &model_path, const int frame_width, const int frame_height,
                           const std::string &ref_img_path, const cv::Mat &cam_matrix,
                           const cv::_InputOutputArray &dist_coeffs) : model(model_path),
                                                                       feature_matcher(
                                                                           frame_width, frame_height, ref_img_path,
                                                                           cam_matrix, dist_coeffs),
                                                                       feature_printer(frame_width, frame_height) {
}

int ModelPrinter::draw(const cv::Mat &input_frame) {
    glm::mat4 mvp;
    const int status = feature_matcher.compute_mvp(0.0, input_frame, mvp);

    // feature_printer.draw(feature_matcher.kps2, glm::vec4(0.0, 0.0, 0.0, 1.0));
    feature_printer.draw(feature_matcher.pts2, glm::vec4(1.0, 0.0, 0.0, 1.0));

    if (status != 0) {
        return status;
    }

    glEnable(GL_DEPTH_TEST);

    model.draw(mvp);

    return 0;
}
