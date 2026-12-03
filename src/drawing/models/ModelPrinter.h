//
// Created by uni on 11/29/26.
//

#ifndef VCPROJECT_MODELPRINTER_H
#define VCPROJECT_MODELPRINTER_H

#include <string>

#include "../FeatureMatcher.h"
#include "../FeaturePrinter.h"
#include "Model.h"

class ModelPrinter {
public:
    explicit ModelPrinter(const std::string &model_path, int frame_width, int frame_height,
                          const std::string &ref_img_path, const cv::Mat &cam_matrix,
                          const cv::_InputOutputArray &dist_coeffs);

    int draw(const cv::Mat &input_frame);

private:
    Model model_path;
    FeatureMatcher feature_matcher;
    FeaturePrinter feature_printer;
};


#endif //VCPROJECT_MODELPRINTER_H
