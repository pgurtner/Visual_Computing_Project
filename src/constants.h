//
// Created by uni on 11/21/26.
//

#ifndef VCPROJECT_CONSTANTS_H
#define VCPROJECT_CONSTANTS_H

//#define EXPERIMENTS_ACTIVE
//#define EXPERIMENT_WEBCAM_ACCURACY
//#define EXPERIMENT_FEATURE_COUNT_JITTER_CORRELATION
//#define EXPERIMENT_WEBCAM_SPEED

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

// webcam, quite good rms of about 0.3
const cv::Mat camera_matrix = (cv::Mat_<double>(3, 3) <<
                               1138.029032156122, 0.0, 948.2439664377225,
                               0.0, 1138.386376534321, 551.2355464271384,
                               0.0, 0.0, 1.0
);

const cv::Mat distortion_coefficients = (cv::Mat_<double>(1, 5) <<
                                         0.04665936193552789, -0.06537684909766786, 0.001407235335730528, -
                                         0.0003732660070107064, -0.001691885082657022);


// // phone, with bad rms of about 1.0, all casually reachable camera postprocessing features were already disabled
// const cv::Mat camera_matrix = (cv::Mat_<double>(3, 3) <<
//                                2837.930589294278, 0.0, 1551.748699812183,
//                                0.0, 2838.494307129887, 2071.222613738912,
//                                0.0, 0.0, 1.0);
//
// const cv::Mat distortion_coefficients = (cv::Mat_<double>(1, 5) <<
//                                          0.2309160947707891, -1.773699065901258, 0.0004848006799945059,
//                                          0.0003652488840190838, 4.064317119826035);
//

// large printout ar target from lecture: 20 x 20 cm
// ar target on phone: 6.5 x 6.5 cm
// todo measure sizes on phone screen
constexpr float physical_width = 0.2;
constexpr float physical_height = 0.2;

#endif //VCPROJECT_CONSTANTS_H
