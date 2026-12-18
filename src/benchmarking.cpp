//
// Created by uni on 12/18/26.
//

#include "benchmarking.h"
#include <chrono>
#include <functional>
#include <string>
#include <iostream>

namespace Benchmarking {
    using std::chrono_literals::operator ""s;

    const std::chrono::microseconds logging_start(7s);
    const std::chrono::microseconds experiment_end(20s);

    static std::chrono::time_point<std::chrono::system_clock> application_start;

    void start_logging_countdown() {
        application_start = std::chrono::high_resolution_clock::now();
    }

    static std::chrono::microseconds application_runtime() {
        const auto now =
                std::chrono::high_resolution_clock::now();

        const auto duration =
                std::chrono::duration_cast<std::chrono::microseconds>(
                    now - application_start);

        return duration;
    }

    bool is_logging_active() {
        return application_runtime() >= logging_start;
    }

    bool is_experiment_finished() {
        return application_runtime() >= experiment_end + logging_start;
    }

    void runtime(const std::string &title, const std::function<void()> &f) {
        const auto start =
                std::chrono::high_resolution_clock::now();

        f();

        const auto stop =
                std::chrono::high_resolution_clock::now();

        const auto duration =
                std::chrono::duration_cast<std::chrono::microseconds>(
                    stop - start);

        if (is_logging_active()) {
            std::cout << title << ": "
                    << duration.count()
                    << ";" << std::endl;
        }
    }
}
