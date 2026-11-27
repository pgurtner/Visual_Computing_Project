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
                                                                          feature_printer(width, height),
                                                                          physical_width(0.065), physical_height(0.065),
                                                                          cam_matrix(cam_matrix),
                                                                          dist_coeffs(dist_coeffs) {
    const cv::Mat ref = cv::imread(ref_img_path, cv::IMREAD_GRAYSCALE);
    if (ref.empty()) {
        throw std::runtime_error("Could not load reference image.");
    }

    ref_width = ref.cols;
    ref_height = ref.rows;

    sift = cv::SIFT::create(2000);
    sift->detectAndCompute(ref, cv::noArray(), kps1, desc1);

    matcher = cv::BFMatcher::create(cv::NORM_L2);

    opengl_projection = compute_opengl_projection();

    // todo: understand model matrix
    // the problem is that the cube coordinate system differs from the object point system
    // todo what does this constructor do?
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(
                               physical_width / 2.0f,
                               physical_height / 2.0f,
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

    // todo: this is extremely implicit input from the compute_mvp call and breaks very easily when changing the code structure, maybe add a post_drawing_call method to the parent class instead
    feature_printer.draw(kps2, glm::vec4(0.0, 0.0, 0.0, 1.0));
    feature_printer.draw(pts2, glm::vec4(1.0, 0.0, 0.0, 1.0));

    return status;
}

int PoseEstimatedGeometryPrinter::compute_mvp(const float theta, const cv::Mat &input_frame, glm::mat4 &mvp) {
    clean_up_draw_call();

    sift->detectAndCompute(input_frame, cv::noArray(), kps2, desc2);

    if (desc2.empty()) {
        // no features in webcam
        return 1;
    }

    matcher->knnMatch(desc1, desc2, matches, 2);

    // several other options available, see below
    pick_matches_by_ratio();

    if (pts1.size() < 4) {
        // too few matched keypoints
        return 1;
    }

    // find homography ===============================================
    // TODO: use actual scaling factors
    const float scaleX_ = physical_width / static_cast<float>(ref_width);
    //0.21/640; //physicalWidth / imageWidth (e.g. 0.21m / 640px)
    const float scaleY_ = physical_height / static_cast<float>(ref_height);
    //0.15/480; //physicalHeight / imageHeight (e.g. 0.15m / 480px)

    for (const auto &p: pts1)
        objPts.push_back({
            p.x * scaleX_, // pixel col → metric X
            p.y * scaleY_, // pixel row → metric Y
            0.0f // Z = 0 by assumption
        });

    // - find inliers with ransac
    // todo: claude said ippe is better for coplanar points, understand this and make own decision
    const bool ok = cv::solvePnPRansac(
        objPts, pts2,
        cam_matrix, dist_coeffs,
        rvec, tvec,
        /*useExtrinsicGuess=*/false,
        /*iterationsCount=*/200,
        /*reprojectionError=*/4.0f,
        /*confidence=*/0.99,
        inliers,
        cv::SOLVEPNP_IPPE
    );

    if (!ok || inliers.size() < 4) {
        // no homography found
        return 1;
    }

    // Refine on inliers only
    for (const int idx: inliers) {
        inlierObj.push_back(objPts[idx]);
        inlierImg.push_back(pts2[idx]);
    }

    // todo: claude said ippe is better for coplanar points, understand this and make own decision
    cv::solvePnP(inlierObj, inlierImg, cam_matrix, dist_coeffs,
                 rvec, tvec, /*useExtrinsicGuess=*/true,
                 cv::SOLVEPNP_IPPE);

    // set MVP matrix
    // todo handle distortion
    cv::Mat R;
    cv::Rodrigues(rvec, R);

    const glm::mat4 view(
        R.at<double>(0, 0), -R.at<double>(1, 0), -R.at<double>(2, 0), 0.0,
        R.at<double>(0, 1), -R.at<double>(1, 1), -R.at<double>(2, 1), 0.0,
        R.at<double>(0, 2), -R.at<double>(1, 2), -R.at<double>(2, 2), 0.0,
        tvec.at<double>(0), -tvec.at<double>(1), -tvec.at<double>(2), 1.0);

    mvp = opengl_projection * view * model;

    return 0;
}

// approach by [Song Ho Ahn](https://www.songho.ca/opengl/gl_projectionmatrix.html#overview) (accessed on 26.11.2026), Claude gives equivalent results
glm::mat4 PoseEstimatedGeometryPrinter::compute_opengl_projection() {
    // this depends on cam_matrix actually being a double matrix
    const double fx = cam_matrix.at<double>(0, 0);
    const double fy = cam_matrix.at<double>(1, 1);
    const double cx = cam_matrix.at<double>(0, 2);
    const double cy = cam_matrix.at<double>(1, 2);

    // set these two as close together as application allows it
    constexpr double near = 0.01;
    constexpr double far = 10.0;

    // todo: understand these, constructed by claude, seems like basic geometry
    double l = -near * cx / fx, r = near * (width - cx) / fx;
    double t = near * cy / fy, b = -near * (height - cy) / fy;

    const glm::mat4 P(
        2 * near / (r - l), 0.0, 0.0, 0.0,
        0.0, 2 * near / (t - b), 0.0, 0.0,
        (r + l) / (r - l), (t + b) / (t - b), -(far + near) / (far - near), -1.0,
        0.0, 0.0, -2 * far * near / (far - near), 0.0);

    return P;
}

void PoseEstimatedGeometryPrinter::clean_up_draw_call() {
    // empty vectors ========================================0
    pts1.clear();
    pts2.clear();
    objPts.clear();
    inlierImg.clear();
    inlierObj.clear();
    inliers.clear();

    // todo: are these necessary or are they overwritten either way by the respective methods?
    matches.clear();
    kps2.clear();
}

void PoseEstimatedGeometryPrinter::pick_matches() {
    for (const auto &match: matches) {
        if (match.size() < 2) continue;

        if (match[0].distance < 0.8 * match[1].distance) {
            pts1.push_back(kps1[match[0].queryIdx].pt);
            pts2.push_back(kps2[match[0].trainIdx].pt);
        }
    }
}

void PoseEstimatedGeometryPrinter::pick_matches_by_ratio() {
}

// todo: both bijection approaches are implemented greedily, their performance might be improved by computing the global optimum under the bijection restriction
void PoseEstimatedGeometryPrinter::pick_matches_with_bijection() {
    // enforce bijection
    usedReferenceFeatures.assign(desc1.rows, false);
    usedWebcamFeatures.assign(desc2.rows, false);

    for (const auto &match: matches) {
        if (match.size() < 2) continue;

        if (match[0].distance < 0.8 * match[1].distance) {
            const int refIdx = match[0].queryIdx;
            const int webcamIdx = match[0].trainIdx;

            // enforce a 1:1 feature mapping
            // it seemed like far too many features got mapped from reference to webcam
            // no idea if this is a proper solution
            if (!usedReferenceFeatures[refIdx] && !usedWebcamFeatures[webcamIdx]) {
                pts1.push_back(kps1[match[0].queryIdx].pt);
                pts2.push_back(kps2[match[0].trainIdx].pt);

                usedReferenceFeatures[refIdx] = true;
                usedWebcamFeatures[webcamIdx] = true;
            }
        }
    }
}

void PoseEstimatedGeometryPrinter::pick_matches_with_onesided_bijection() {
    // the found matches depend on the iteration order
    // enforce one-sided 1:1 mapping
    usedWebcamFeatures.assign(desc2.rows, false);
    for (const auto &match: matches) {
        if (match.size() < 2) continue;

        if (match[0].distance < 0.8 * match[1].distance) {
            const int webcamIdx = match[0].trainIdx;

            // enforce a 1:1 feature mapping
            // it seemed like far too many features got mapped from reference to webcam
            // no idea if this is a proper solution
            if (!usedWebcamFeatures[webcamIdx]) {
                pts1.push_back(kps1[match[0].queryIdx].pt);
                pts2.push_back(kps2[match[0].trainIdx].pt);

                usedWebcamFeatures[webcamIdx] = true;
            }
        }
    }
}
