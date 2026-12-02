//
// Created by uni on 11/29/26.
//

#include "ModelPrinter.h"

ModelPrinter::ModelPrinter(const std::string &model_path) : model(model_path) {
}

void ModelPrinter::draw() const {
    const ShaderProgram shaders("shaders/models/...", "shaders/models/...");
    model.draw(shaders);
}
