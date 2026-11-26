//
// Created by uni on 11/21/26.
//

#ifndef VCPROJECT_CONSTANTS_H
#define VCPROJECT_CONSTANTS_H

#include <vector>
#include <glm/glm.hpp>
#include <glad/glad.h>
#include <opencv2/opencv.hpp>

// for portability
constexpr float PI = 3.14159265358979323846f;

const std::vector<glm::vec3> cube_geometry = {
    {-1, -1, -1},
    {1, -1, -1},
    {1, 1, -1},
    {-1, 1, -1},

    {-1, -1, 1},
    {1, -1, 1},
    {1, 1, 1},
    {-1, 1, 1}
};

const std::vector<GLuint> cube_line_indices = {
    // Back face
    0, 1,
    1, 2,
    2, 3,
    3, 0,

    // Front face
    4, 5,
    5, 6,
    6, 7,
    7, 4,

    // Connecting edges
    0, 4,
    1, 5,
    2, 6,
    3, 7
};

const std::vector<float> camera_canvas = {
    // position      // UV
    -1.0f, -1.0f, 0.0f, 1.0f,
    1.0f, -1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 0.0f,
    -1.0f, 1.0f, 0.0f, 0.0f
};

const std::vector<GLuint> camera_canvas_indices = {
    0, 1, 2,
    2, 3, 0
};

// todo update to improved camera parameters, these are from assignment 2 with rms around 0.72
const cv::Mat camera_matrix = (cv::Mat_<double>(3, 3) <<
                               1165.973990268722, 0, 948.4266468945146,
                               0, 1169.801765931403, 532.6972418223444,
                               0, 0, 1
);

const cv::Mat distortion_coefficients = (cv::Mat_<double>(1, 5) <<
                                         0.04695053907017958, 0.03864341811123936, -0.004582807611581076, -
                                         0.0004132539769253393, -0.1862386637505793);


#endif //VCPROJECT_CONSTANTS_H
