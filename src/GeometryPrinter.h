//
// Created by uni on 11/19/26.
//

#ifndef VCPROJECT_GEOMETRYPRINTER_H
#define VCPROJECT_GEOMETRYPRINTER_H

#include <glad/glad.h>
#include <opencv2/opencv.hpp>


#include "ShaderProgram.h"

class GeometryPrinter {
public:
    GeometryPrinter(int width, int height);
    ~GeometryPrinter ();
    int draw (float theta, const cv::Mat& input_frame) const;

protected:
    int compute_mvp (float theta, const cv::Mat& input_frame, glm::mat4& mvp) const;

    ShaderProgram shaders;
    GLuint cube_VAO;
    GLuint vertexBufferID;
    GLuint indexBufferID;
    int width;
    int height;
};


#endif //VCPROJECT_GEOMETRYPRINTER_H
