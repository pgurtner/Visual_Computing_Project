//
// Created by uni on 11/23/26.
//

#include "PoseEstimatedGeometryPrinter.h"

PoseEstimatedGeometryPrinter::PoseEstimatedGeometryPrinter (const int width, const int height, const std::string& ref_img_path, const cv::Mat& cam_matrix, const cv::Mat& dist_coeffs) : GeometryPrinter(width, height), cam_matrix(cam_matrix), dist_coeffs(dist_coeffs) {
    const cv::Mat ref = cv::imread(ref_img_path, cv::IMREAD_GRAYSCALE);
    if (ref.empty()) {
        throw std::runtime_error ("Could not load reference image.");
    }

    ref_width = ref.cols;
    ref_height = ref.rows;

    sift = cv::SIFT::create( 2000);
    sift->detectAndCompute(ref, cv::noArray(), kps1, desc1);

    matcher = cv::BFMatcher::create(cv::NORM_L2);
}

int PoseEstimatedGeometryPrinter::compute_mvp (const float theta, const cv::Mat& input_frame, glm::mat4& mvp) {
    sift->detectAndCompute(input_frame, cv::noArray(), kps2, desc2);
    matcher->knnMatch(desc1, desc2, matches, 2);

    // enforce one-sided 1:1 mapping
    usedWebcamFeatures.assign(desc2.rows, false);
    for (const auto& match : matches) {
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

    if (pts1.size() < 4) {
        std::cerr << "too few matched keypoints for pose estimation" << std::endl;
        return 1;
    }

    // find homography ===============================================
    // TODO: use actual scaling factors
    constexpr float physicalHeight = 0.065;
    constexpr float physicalWidth = 0.065;
    const float scaleX_ = physicalWidth / static_cast<float>(ref_width);//0.21/640; //physicalWidth / imageWidth (e.g. 0.21m / 640px)
    const float scaleY_ = physicalHeight / static_cast<float>(ref_height);//0.15/480; //physicalHeight / imageHeight (e.g. 0.15m / 480px)
    for (const auto& p : pts1)
        objPts.push_back({
        p.x * scaleX_, // pixel col → metric X
        p.y * scaleY_, // pixel row → metric Y
        0.0f // Z = 0 by assumption
            });

    // - find inliers with ransac
    const bool ok = cv::solvePnPRansac(
        objPts, pts2,
        cam_matrix, dist_coeffs,
        rvec, tvec,
        /*useExtrinsicGuess=*/false,
        /*iterationsCount=*/200,
        /*reprojectionError=*/4.0f,
        /*confidence=*/0.99,
        inliers,
        cv::SOLVEPNP_ITERATIVE
        );

    if (!ok || inliers.size() < 4) {
        std::cerr << "no homography found" << std::endl;
        return 1;
    }

    // Refine on inliers only
    for (const int idx : inliers)
    {
        inlierObj.push_back(objPts[idx]);
        inlierImg.push_back(pts2[idx]);
    }

    cv::solvePnP(inlierObj, inlierImg, cam_matrix, dist_coeffs,
    rvec, tvec, /*useExtrinsicGuess=*/true,
    cv::SOLVEPNP_ITERATIVE);

    // todo compute mvp in opengl coordinate system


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

    return 0;
}
