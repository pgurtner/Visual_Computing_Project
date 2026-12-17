//
// Created by uni on 11/29/26.
//

#ifndef VCPROJECT_MODELPRINTER_H
#define VCPROJECT_MODELPRINTER_H

#include <string>

#include "../FeaturePrinter.h"
#include "../feature_matching.h"
#include "Model.h"

struct Pkmn {
    Model model;
    FeatureMatching::FeatureRepresentation features;
};

class ModelPrinter {
public:
    explicit ModelPrinter(int frame_width, int frame_height);

    int draw(const cv::Mat &input_frame, int periodic_counter);

    ModelPrinter(const ModelPrinter &) = delete;

    ModelPrinter &operator=(const ModelPrinter &) = delete;

    ModelPrinter(ModelPrinter &&) noexcept = default;

    ModelPrinter &operator=(ModelPrinter &&) noexcept = default;

private:
    void init_pkmn(const std::string &target_path, const std::string &model_path);

    int select_pkmn(FeatureMatching::FeatureRepresentation &input_features);

    // todo features_config and opengl_conversion are defacto static
    FeatureMatching::FeatureConfig features_config;
    FeatureMatching::RobustMatchingContext matching_ctx;
    glm::mat4 opengl_conversion;

    std::vector<Pkmn> pkmns;
    int current_pkmn;

    // vectors etc. for the last pose estimation call to minimize memory allocations
    cv::Mat R, rvec, tvec;
    std::vector<cv::Point3f> inlier_target_obj_pts;
    std::vector<cv::Point2f> inlier_input_pts;
};


#endif //VCPROJECT_MODELPRINTER_H
