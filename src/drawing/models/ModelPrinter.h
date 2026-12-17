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
    explicit ModelPrinter(int frame_width, int frame_height,
                          const cv::Mat &cam_matrix,
                          const cv::_InputOutputArray &dist_coeffs);

    int draw(const cv::Mat &input_frame, int periodic_counter);

    ModelPrinter(const ModelPrinter &) = delete;

    ModelPrinter &operator=(const ModelPrinter &) = delete;

    ModelPrinter(ModelPrinter &&) noexcept = default;

    ModelPrinter &operator=(ModelPrinter &&) noexcept = default;

private:
    void init_pkmn(const std::string &target_path, const std::string &model_path);

    int select_pkmn(const cv::Mat &input_frame) const;

    cv::Mat camera_matrix;
    cv::_InputOutputArray dist_coefficients;
    int frame_width;
    int frame_height;

    cv::Ptr<cv::SIFT> sift;
    cv::Ptr<cv::BFMatcher> matcher;

    // don't want to handle move semantics, so separate vectors it is
    std::vector<Model> models;
    std::vector<FeatureMatcher> feature_matchers;
    std::vector<std::vector<cv::KeyPoint> > keypoints;
    std::vector<cv::Mat> descriptors;
    std::vector<float> target_widths;
    std::vector<float> target_heights;

    int current_pkmn;
};


#endif //VCPROJECT_MODELPRINTER_H
