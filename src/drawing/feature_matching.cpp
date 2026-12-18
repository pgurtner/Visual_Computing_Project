//
// Created by uni on 12/17/26.
//

#include "feature_matching.h"
#include <string>
#include <opencv2/opencv.hpp>
#include <opencv2/features2d.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "../benchmarking.h"
#include "../constants.h"

namespace FeatureMatching {
    FeatureConfig::FeatureConfig()
        : feature_alg(cv::SIFT::create(2000)),
          matcher(cv::BFMatcher::create(cv::NORM_L2)) {
    }

    void RobustMatchingContext::clean_up() {
        target_pts.clear();
        input_pts.clear();
        target_obj_pts.clear();
        matches.clear();
        inliers.clear();

        rvec = cv::Scalar(0, 0, 0);
        tvec = cv::Scalar(0, 0, 0);

        rvecs.clear();
        tvecs.clear();
    }

    int RobustMatchingContext::get_inlier_count() const {
        return inliers.size();
    }

    void compute_features(const FeatureConfig &cfg, const cv::Mat &ref_img, FeatureRepresentation &rep) {
        cfg.feature_alg->detectAndCompute(ref_img, cv::noArray(), rep.keypoints, rep.descriptor);

        rep.width = static_cast<float>(ref_img.cols);
        rep.height = static_cast<float>(ref_img.rows);
    }

    void compute_features(const FeatureConfig &cfg, const std::string &ref_img_path, FeatureRepresentation &rep) {
        const cv::Mat ref = cv::imread(ref_img_path, cv::IMREAD_GRAYSCALE);
        if (ref.empty()) {
            throw std::runtime_error("Could not load reference image.");
        }

        compute_features(cfg, ref, rep);
    }

    static void pick_matches_with_onesided_bijection(RobustMatchingContext &ctx, const FeatureRepresentation &left,
                                                     const FeatureRepresentation &right) {
        // the found matches depend on the iteration order
        // enforce one-sided 1:1 mapping
        ctx.used_webcam_features.assign(right.descriptor.rows, false);
        for (const auto &match: ctx.matches) {
            if (match.size() < 2) continue;

            if (match[0].distance < 0.8 * match[1].distance) {
                const int webcamIdx = match[0].trainIdx;

                // enforce a 1:1 feature mapping
                // it seemed like far too many features got mapped from reference to webcam
                // no idea if this is a proper solution
                if (!ctx.used_webcam_features[webcamIdx]) {
                    ctx.target_pts.push_back(left.keypoints[match[0].queryIdx].pt);
                    ctx.input_pts.push_back(right.keypoints[match[0].trainIdx].pt);

                    ctx.used_webcam_features[webcamIdx] = true;
                }
            }
        }
    }

    int compute_robust_matches(const FeatureConfig &cfg, const FeatureRepresentation &target,
                               const FeatureRepresentation &input, const int n_iter,
                               RobustMatchingContext &ctx) {
        ctx.clean_up();

        if (target.descriptor.empty() || input.descriptor.empty()) {
            // not enough descriptors
            return 1;
        }

        cfg.matcher->knnMatch(target.descriptor, input.descriptor, ctx.matches, 2);

        pick_matches_with_onesided_bijection(ctx, target, input);

        if (ctx.target_pts.size() < 4) {
            // not enough matched points
            return 2;
        }

        const float scale_x = physical_width / target.width;
        const float scale_y = physical_height / target.height;

        for (const auto &p: ctx.target_pts) {
            ctx.target_obj_pts.emplace_back(
                p.x * scale_x,
                p.y * scale_y,
                0.0f
            );
        }

        const bool ok = cv::solvePnPRansac(
            ctx.target_obj_pts, ctx.input_pts,
            camera_matrix, cv::noArray(),
            ctx.rvec, ctx.tvec,
            /*useExtrinsicGuess=*/false,
            /*iterationsCount=*/n_iter,
            /*reprojectionError=*/4.0f,
            /*confidence=*/0.99,
            ctx.inliers,
            cv::SOLVEPNP_ITERATIVE //cv::SOLVEPNP_IPPE
        );

        if (!ok) {
            // something failed in RANSAC
            return 3;
        }

        return 0;
    }


    int compute_pose(PoseEstimationContext &ctx, glm::mat4 &pose) {
        if (ctx.inlier_target_obj_pts.size() < 4) {
            // at least four inliers are needed
            return 1;
        }


        int solutions = cv::solvePnPGeneric(
            ctx.inlier_target_obj_pts,
            ctx.inlier_input_pts,
            camera_matrix,
            cv::noArray(),
            ctx.rvecs,
            ctx.tvecs,
            true,
            cv::SOLVEPNP_ITERATIVE,
            ctx.rvec,
            ctx.tvec,
            ctx.reprojection_error
        );

        if (solutions > 1) {
            std::cout << "Number of solutions: " << solutions << std::endl;
        }
        // todo maybe this can be avoided by some pointer magic and assuming that solvePnPGeneric will never write more than one element into rvecs/tvecs
        ctx.rvec = ctx.rvecs[0];
        ctx.tvec = ctx.tvecs[0];
        Benchmarking::log("reprojection_error", ctx.reprojection_error);

        if (solutions == 0) {
            // something failed in PnP
            return 2;
        }

        // set MVP matrix
        cv::Rodrigues(ctx.rvec, ctx.R);

        const glm::mat4 view(
            ctx.R.at<double>(0, 0), -ctx.R.at<double>(1, 0), -ctx.R.at<double>(2, 0), 0.0,
            ctx.R.at<double>(0, 1), -ctx.R.at<double>(1, 1), -ctx.R.at<double>(2, 1), 0.0,
            ctx.R.at<double>(0, 2), -ctx.R.at<double>(1, 2), -ctx.R.at<double>(2, 2), 0.0,
            ctx.tvec.at<double>(0), -ctx.tvec.at<double>(1), -ctx.tvec.at<double>(2), 1.0);

        pose = view;

        return 0;
    }

    // approach by [Song Ho Ahn](https://www.songho.ca/opengl/gl_projectionmatrix.html#overview) (accessed on 26.11.2026), Claude gives equivalent results
    glm::mat4 compute_opengl_projection(const int frame_width, const int frame_height) {
        // this depends on cam_matrix actually being a double matrix
        const double fx = camera_matrix.at<double>(0, 0);
        const double fy = camera_matrix.at<double>(1, 1);
        const double cx = camera_matrix.at<double>(0, 2);
        const double cy = camera_matrix.at<double>(1, 2);

        // set these two as close together as application allows it
        constexpr double near = 0.01;
        constexpr double far = 10.0;

        // todo: understand these, constructed by claude, seems like basic geometry
        double l = -near * cx / fx, r = near * (frame_width - cx) / fx;
        double t = near * cy / fy, b = -near * (frame_height - cy) / fy;

        const glm::mat4 P(
            2 * near / (r - l), 0.0, 0.0, 0.0,
            0.0, 2 * near / (t - b), 0.0, 0.0,
            (r + l) / (r - l), (t + b) / (t - b), -(far + near) / (far - near), -1.0,
            0.0, 0.0, -2 * far * near / (far - near), 0.0);

        return P;
    }
}
