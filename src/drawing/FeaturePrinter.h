//
// Created by uni on 11/27/26.
//

#ifndef VCPROJECT_FEATUREPRINTER_H
#define VCPROJECT_FEATUREPRINTER_H
#include <vector>

#include "GeometryPrinter.h"


class FeaturePrinter {
public:
    FeaturePrinter(int frame_width, int frame_height);

    ~FeaturePrinter();

    FeaturePrinter(const FeaturePrinter &) = delete;

    FeaturePrinter &operator=(const FeaturePrinter &) = delete;

    FeaturePrinter(FeaturePrinter &&) noexcept = default;

    FeaturePrinter &operator=(FeaturePrinter &&) noexcept = default;

    int draw(const std::vector<cv::KeyPoint> &keypoints, const glm::vec4 &color) const;

    int draw(const std::vector<cv::Point2f> &points, const glm::vec4 &color) const;

    int draw(const std::vector<glm::vec2> &points, const glm::vec4 &color) const;

private:
    int frame_width, frame_height;
    ShaderProgram shaders;
    GLuint features_VAO;
    GLuint point_buffer_ID;
};


#endif //VCPROJECT_FEATUREPRINTER_H
