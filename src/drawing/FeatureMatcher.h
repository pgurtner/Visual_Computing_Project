//
// Created by uni on 12/3/26.
//

#ifndef VCPROJECT_FEATUREMATCHER_H
#define VCPROJECT_FEATUREMATCHER_H

#include <opencv2/opencv.hpp>
#include <opencv2/features2d.hpp>
#include <glm/gtc/matrix_transform.hpp>

// todo this is more like an internal thing of FeatureMatcher, maybe C++ has something to keep it hidden inside the class
// context for compute_mvp calls to avoid freeing and reallocating several vectors all the time
struct MatchingContext {
public:
    void clean_up_draw_call();

    friend class FeatureMatcher;

private:
    std::vector<cv::KeyPoint> kps1, kps2;
    cv::Mat desc1, desc2;
    std::vector<std::vector<cv::DMatch> > matches;
    std::vector<cv::Point2f> pts1, pts2;
    std::vector<bool> usedWebcamFeatures;
    std::vector<bool> usedReferenceFeatures;
    std::vector<cv::Point3f> objPts;

    std::vector<int> inliers;
    std::vector<cv::Point3f> inlierObj;
    std::vector<cv::Point2f> inlierImg;
    cv::Mat rvec;
    cv::Mat tvec;
    cv::Mat R;
};

inline void MatchingContext::clean_up_draw_call() {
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

class FeatureMatcher {
public:
    FeatureMatcher(int frame_width, int frame_height, const std::string &ref_img_path, const cv::Mat &camera_matrix,
                   const cv::_InputOutputArray &dist_coeffs);

    int compute_mvp(float theta, const cv::Mat &input_frame, glm::mat4 &mvp);

    FeatureMatcher(const FeatureMatcher &) = delete;

    FeatureMatcher &operator=(const FeatureMatcher &) = delete;

    FeatureMatcher(FeatureMatcher &&) noexcept = default;

    FeatureMatcher &operator=(FeatureMatcher &&) noexcept = default;

private:
    glm::mat4 compute_opengl_projection();

    void pick_matches();

    void pick_matches_by_ratio();

    void pick_matches_with_bijection();

    void pick_matches_with_onesided_bijection();

    int ref_width, ref_height, frame_width, frame_height;
    cv::Mat cam_matrix;
    cv::_InputOutputArray dist_coefficients;
    glm::mat4 opengl_projection;

    cv::Ptr<cv::SIFT> sift;
    cv::Ptr<cv::DescriptorMatcher> matcher;
    MatchingContext mctx;
};

#endif //VCPROJECT_FEATUREMATCHER_H
