//
// Created by uni on 11/23/26.
//

#ifndef VCPROJECT_POSEESTIMATEDGEOMETRYPRINTER_H
#define VCPROJECT_POSEESTIMATEDGEOMETRYPRINTER_H
#include "GeometryPrinter.h"
#include <opencv2/opencv.hpp>
#include <opencv2/features2d.hpp>

#include "FeaturePrinter.h"


class PoseEstimatedGeometryPrinter : public GeometryPrinter {
public:
    PoseEstimatedGeometryPrinter(int width, int height, const std::string &ref_img_path, const cv::Mat &cam_matrix,
                                 const cv::_InputOutputArray &dist_coeffs);

    int draw(float theta, const cv::Mat &input_frame) override;

protected:
    int compute_mvp(float theta, const cv::Mat &input_frame, glm::mat4 &mvp) override;

private:
    glm::mat4 compute_opengl_projection();

    void pick_matches();

    void pick_matches_by_ratio();

    void pick_matches_with_bijection();

    void pick_matches_with_onesided_bijection();

    void clean_up_draw_call();

    FeaturePrinter feature_printer;

    cv::Mat cam_matrix;
    cv::_InputOutputArray dist_coeffs;
    glm::mat4 opengl_projection, model;
    double physical_width, physical_height;

    cv::Ptr<cv::SIFT> sift;
    cv::Ptr<cv::DescriptorMatcher> matcher;

    // vectors for pose estimation to avoid reallocating them in each draw
    // todo: initialize with size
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


    int ref_width, ref_height;
};


#endif //VCPROJECT_POSEESTIMATEDGEOMETRYPRINTER_H
