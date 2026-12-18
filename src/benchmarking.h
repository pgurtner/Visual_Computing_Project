//
// Created by uni on 12/18/26.
//

#ifndef VCPROJECT_BENCHMARKING_H
#define VCPROJECT_BENCHMARKING_H

#include <string>
#include <functional>
#include <iostream>

namespace Benchmarking {
    bool is_logging_active();

    void start_logging_countdown();

    bool is_experiment_finished();

    void runtime(const std::string &title, const std::function<void()> &f);

    template<typename T>
    void log(const std::string &msg, T value) {
        if (is_logging_active()) {
            std::cout << msg << ": " << value << ";" << std::endl;
        }
    }
}
#endif //VCPROJECT_BENCHMARKING_H
