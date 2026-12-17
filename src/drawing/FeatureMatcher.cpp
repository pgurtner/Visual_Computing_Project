//
// Created by uni on 12/3/26.
//

#include "FeatureMatcher.h"
#include <glm/gtc/matrix_transform.hpp>

#include "../constants.h"

FeatureMatcher::FeatureMatcher(const int frame_width, const int frame_height,
                               const std::string &ref_img_path, const cv::Mat &camera_matrix,
                               const cv::_InputOutputArray &
                               dist_coeffs) : frame_width(frame_width), frame_height(frame_height),
                                              cam_matrix(camera_matrix),
                                              dist_coefficients(dist_coeffs) {
    const cv::Mat ref = cv::imread(ref_img_path, cv::IMREAD_GRAYSCALE);
    if (ref.empty()) {
        throw std::runtime_error("Could not load reference image.");
    }

    ref_width = ref.cols;
    ref_height = ref.rows;

    sift = cv::SIFT::create(2000);
    sift->detectAndCompute(ref, cv::noArray(), mctx.kps1, mctx.desc1);

    matcher = cv::BFMatcher::create(cv::NORM_L2);

    opengl_projection = compute_opengl_projection();
}


int FeatureMatcher::compute_mvp(const float theta, const cv::Mat &input_frame, glm::mat4 &mvp) {
    mctx.clean_up_draw_call();

    sift->detectAndCompute(input_frame, cv::noArray(), mctx.kps2, mctx.desc2);

#ifdef EXPERIMENT_WEBCAM_ACCURACY
    std::cout << "EXPERIMENT_WEBCAM_ACCURACY: " << kps2.size() << std::endl;
#endif
#ifdef EXPERIMENT_FEATURE_COUNT_JITTER_CORRELATION
    std::cout << "EXPERIMENT_FEATURE_COUNT_JITTER_CORRELATION: " << kps2.size() << std::endl;
#endif

    if (mctx.desc2.empty()) {
        // no features in webcam
        return 1;
    }

    matcher->knnMatch(mctx.desc1, mctx.desc2, mctx.matches, 2);

    // several other options available, see below
    pick_matches_with_onesided_bijection();

    if (mctx.pts1.size() < 4) {
        // too few matched keypoints
        return 2;
    }

    // find homography ===============================================
    const float scaleX_ = physical_width / static_cast<float>(ref_width);
    const float scaleY_ = physical_height / static_cast<float>(ref_height);

    for (const auto &p: mctx.pts1)
        mctx.objPts.push_back({
            p.x * scaleX_, // pixel col → metric X
            p.y * scaleY_, // pixel row → metric Y
            0.0f // Z = 0 by assumption
        });

    // - find inliers with ransac
    // todo: claude said ippe is better for coplanar points, understand this and make own decision
    const bool ok = cv::solvePnPRansac(
        mctx.objPts, mctx.pts2,
        cam_matrix, dist_coefficients,
        mctx.rvec, mctx.tvec,
        /*useExtrinsicGuess=*/false,
        /*iterationsCount=*/200,
        /*reprojectionError=*/4.0f,
        /*confidence=*/0.99,
        mctx.inliers,
        cv::SOLVEPNP_IPPE
    );

#ifdef EXPERIMENT_FEATURE_COUNT_JITTER_CORRELATION
    std::cout << "EXPERIMENT_FEATURE_COUNT_JITTER_CORRELATION: #inliers = " << inliers.size() << std::endl;
#endif

#ifdef EXPERIMENT_WEBCAM_SPEED
    std::cout << "EXPERIMENT_WEBCAM_SPEED: #inliers = " << inliers.size() << std::endl;
#endif

    if (!ok || mctx.inliers.size() < 4) {
        // no homography found
        return 3;
    }

    // Refine on inliers only
    for (const int idx: mctx.inliers) {
        mctx.inlierObj.push_back(mctx.objPts[idx]);
        mctx.inlierImg.push_back(mctx.pts2[idx]);
    }

    // todo: claude said ippe is better for coplanar points, understand this and make own decision
    cv::solvePnP(mctx.inlierObj, mctx.inlierImg, cam_matrix, dist_coefficients,
                 mctx.rvec, mctx.tvec, /*useExtrinsicGuess=*/true,
                 cv::SOLVEPNP_IPPE);

#ifdef EXPERIMENT_FEATURE_COUNT_JITTER_CORRELATION
    //std::cout << "EXPERIMENT_FEATURE_COUNT_JITTER_CORRELATION: rvec = " << rvec << "; tvec = " << tvec << std::endl;
#endif

    // set MVP matrix
    // todo handle distortion
    cv::Rodrigues(mctx.rvec, mctx.R);

    const glm::mat4 view(
        mctx.R.at<double>(0, 0), -mctx.R.at<double>(1, 0), -mctx.R.at<double>(2, 0), 0.0,
        mctx.R.at<double>(0, 1), -mctx.R.at<double>(1, 1), -mctx.R.at<double>(2, 1), 0.0,
        mctx.R.at<double>(0, 2), -mctx.R.at<double>(1, 2), -mctx.R.at<double>(2, 2), 0.0,
        mctx.tvec.at<double>(0), -mctx.tvec.at<double>(1), -mctx.tvec.at<double>(2), 1.0);

    mvp = opengl_projection * view;

    return 0;
}

// approach by [Song Ho Ahn](https://www.songho.ca/opengl/gl_projectionmatrix.html#overview) (accessed on 26.11.2026), Claude gives equivalent results
glm::mat4 FeatureMatcher::compute_opengl_projection() {
    // this depends on cam_matrix actually being a double matrix
    const double fx = cam_matrix.at<double>(0, 0);
    const double fy = cam_matrix.at<double>(1, 1);
    const double cx = cam_matrix.at<double>(0, 2);
    const double cy = cam_matrix.at<double>(1, 2);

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

void FeatureMatcher::pick_matches() {
    for (const auto &match: mctx.matches) {
        if (match.size() < 2) continue;

        if (match[0].distance < 0.8 * match[1].distance) {
            mctx.pts1.push_back(mctx.kps1[match[0].queryIdx].pt);
            mctx.pts2.push_back(mctx.kps2[match[0].trainIdx].pt);
        }
    }
}

void FeatureMatcher::pick_matches_by_ratio() {
    throw std::runtime_error("not implemented yet");
}

// todo: both bijection approaches are implemented greedily, their performance might be improved by computing the global optimum under the bijection restriction
void FeatureMatcher::pick_matches_with_bijection() {
    // enforce bijection
    mctx.usedReferenceFeatures.assign(mctx.desc1.rows, false);
    mctx.usedWebcamFeatures.assign(mctx.desc2.rows, false);

    for (const auto &match: mctx.matches) {
        if (match.size() < 2) continue;

        if (match[0].distance < 0.8 * match[1].distance) {
            const int refIdx = match[0].queryIdx;
            const int webcamIdx = match[0].trainIdx;

            // enforce a 1:1 feature mapping
            // it seemed like far too many features got mapped from reference to webcam
            // no idea if this is a proper solution
            if (!mctx.usedReferenceFeatures[refIdx] && !mctx.usedWebcamFeatures[webcamIdx]) {
                mctx.pts1.push_back(mctx.kps1[match[0].queryIdx].pt);
                mctx.pts2.push_back(mctx.kps2[match[0].trainIdx].pt);

                mctx.usedReferenceFeatures[refIdx] = true;
                mctx.usedWebcamFeatures[webcamIdx] = true;
            }
        }
    }
}

void FeatureMatcher::pick_matches_with_onesided_bijection() {
    // the found matches depend on the iteration order
    // enforce one-sided 1:1 mapping
    mctx.usedWebcamFeatures.assign(mctx.desc2.rows, false);
    for (const auto &match: mctx.matches) {
        if (match.size() < 2) continue;

        if (match[0].distance < 0.8 * match[1].distance) {
            const int webcamIdx = match[0].trainIdx;

            // enforce a 1:1 feature mapping
            // it seemed like far too many features got mapped from reference to webcam
            // no idea if this is a proper solution
            if (!mctx.usedWebcamFeatures[webcamIdx]) {
                mctx.pts1.push_back(mctx.kps1[match[0].queryIdx].pt);
                mctx.pts2.push_back(mctx.kps2[match[0].trainIdx].pt);

                mctx.usedWebcamFeatures[webcamIdx] = true;
            }
        }
    }
}
