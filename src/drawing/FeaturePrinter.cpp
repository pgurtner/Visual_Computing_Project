//
// Created by uni on 11/27/26.
//

#include "FeaturePrinter.h"

FeaturePrinter::FeaturePrinter(const int frame_width, const int frame_height) : frame_width(frame_width),
    frame_height(frame_height), shaders("shaders/feature.vert", "shaders/triangle.frag") {
    glGenVertexArrays(1, &features_VAO);

    // todo is this needed here?
    glBindVertexArray(features_VAO);

    glGenBuffers(1, &point_buffer_ID);
}

FeaturePrinter::~FeaturePrinter() {
    glDeleteBuffers(1, &point_buffer_ID);
}

int FeaturePrinter::draw(const std::vector<cv::KeyPoint> &keypoints, const glm::vec4& color) const {
    std::vector<glm::vec2> points;
    points.reserve(keypoints.size());

    for (auto kpt: keypoints) {
        points.emplace_back(kpt.pt.x, kpt.pt.y);
    }

    return draw(points, color);
}

int FeaturePrinter::draw(const std::vector<cv::Point2f> &points, const glm::vec4& color) const {
    std::vector<glm::vec2> vecs;
    vecs.reserve(points.size());

    for (auto pt: points) {
        vecs.emplace_back(pt.x, pt.y);
    }

    return draw(vecs, color);
}

int FeaturePrinter::draw(const std::vector<glm::vec2> &points, const glm::vec4& color) const {
    glBindVertexArray(features_VAO);

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_PROGRAM_POINT_SIZE);

    glBindBuffer(GL_ARRAY_BUFFER, point_buffer_ID);
    // todo look into how to best draw something that changes with each iteration
    glBufferData(GL_ARRAY_BUFFER, points.size() * sizeof(glm::vec2), points.data(), GL_DYNAMIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0, // attribute
        2, // size
        GL_FLOAT, // type
        GL_FALSE, // normalized?
        sizeof(glm::vec2), // stride - 0= tightly packed
        nullptr // array buffer offset
    );

    shaders.use();
    shaders.setVec4("color", color);
    shaders.setVec2("uImageSize", glm::vec2(frame_width, frame_height));

    glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(points.size()));

    return 0;
}
