#pragma once

#include <iostream>

#include "utils.h"

namespace converter {
    class Scanner {
    public:
        explicit Scanner(
            const std::function<void(const Block&)>& open_callback,
            const std::function<void(std::string_view)>& fill_callback,
            const std::function<void()>& close_callback
            ) : open_callback_(open_callback), fill_callback_(fill_callback), close_callback_(close_callback) {
        }

        void Scan(std::istream& is);

    private:
        std::function<void(const Block&)> open_callback_;
        std::function<void(std::string_view)> fill_callback_;
        std::function<void()> close_callback_;
    };
}
