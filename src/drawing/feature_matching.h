//
// Created by uni on 12/17/26.
//

#ifndef VCPROJECT_FEATURE_MATCHING_H
#define VCPROJECT_FEATURE_MATCHING_H

#include <string>
#include <opencv2/opencv.hpp>
#include <opencv2/features2d.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "../constants.h"

/**
 * usage todo:
 * static: FeatureConfig cfg();
 *
 * list FeatureRepresentation reps;
 * for each image: compute_features(img, reps[i])
 *
 * ----
 * static: RobustMatchingContext ctx;
 *
 * Pkmn selection:
 *  for whatever:
 *      RobustMatch rm;
 *      compute_robust_matches(&cfg, &left, &right, physical_scale, &ctx, &rm);
 *  argmax(get_inlier_count.(rms)) ... // store rm for reuse in pose estimation
 *
 * Pose estimation:
 *  static: PoseEstimationContext ctx;
 *  static: opengl_conversion
 *  RobustMatch rm;
 *  compute_robust_matches(&cfg, &left, &right, physical_scale, &ctx, &rm);
 *
 *  glm::mat4 pose;
 *  compute_pose(&rm, &ctx, &pose);
 *
 *  glm::mat4 mvp = opengl_conversion * pose;
 *
 */

namespace FeatureMatching {
    struct FeatureConfig {
        cv::Ptr<cv::SIFT> feature_alg;
        cv::Ptr<cv::BFMatcher> matcher;

        FeatureConfig();
    };

    // todo: name doesn't fit that physical sizes are also present
    struct FeatureRepresentation {
        std::vector<cv::KeyPoint> keypoints;
        cv::Mat descriptor;

        float width;
        float height;
    };

    struct RobustMatchingContext {
        std::vector<cv::Point2f> target_pts;
        std::vector<cv::Point2f> input_pts;
        std::vector<cv::Point3f> target_obj_pts;
        std::vector<std::vector<cv::DMatch> > matches;
        cv::Mat rvec, tvec;
        std::vector<int> inliers;

        std::vector<bool> used_webcam_features;

        void clean_up();

        int get_inlier_count() const;
    };

    // this is basically just a window to vectors stored somewhere else to keep flexibility while minimizing memory allocations
    struct PoseEstimationContext {
        cv::Mat &R, &rvec, &tvec;
        std::vector<cv::Point3f> &inlier_target_obj_pts;
        std::vector<cv::Point2f> &inlier_input_pts;

        // PoseEstimationContext(cv::Mat &R, const cv::Mat &rvec, const cv::Mat &tvec,
        //                       const std::vector<cv::Point3f> &inlier_target_obj_pts,
        //                       const std::vector<cv::Point2f> &inlier_input_pts);
    };

    void compute_features(const FeatureConfig &cfg, const cv::Mat &ref_img, FeatureRepresentation &rep);

    void compute_features(const FeatureConfig &cfg, const std::string &ref_img_path, FeatureRepresentation &rep);

    int compute_robust_matches(const FeatureConfig &cfg, const FeatureRepresentation &target,
                               const FeatureRepresentation &input, int n_iter,
                               RobustMatchingContext &ctx);

    /**
     *
     * @param match_ctx
     * @param ctx
     * @param pose
     * @return
     *
     * Handing over all inner variables of a compute_robust_matches call is quite unclean but avoiding any memory reallocation
     * is absolute essential for fluent performance (as debugging has shown me in detail :) ).
     */
    int compute_pose(PoseEstimationContext &ctx, glm::mat4 &pose);

    glm::mat4 compute_opengl_projection(int frame_width, int frame_height);
}

#endif //VCPROJECT_FEATURE_MATCHING_H
