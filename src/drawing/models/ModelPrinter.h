//
// Created by uni on 11/29/26.
//

#ifndef VCPROJECT_MODELPRINTER_H
#define VCPROJECT_MODELPRINTER_H

#include <string>

#include "Model.h"

class ModelPrinter {
public:
    explicit ModelPrinter(const std::string& model_path);
    void draw() const;

private:
    Model model;
};


#endif //VCPROJECT_MODELPRINTER_H
