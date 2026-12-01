#pragma once

#include <functional>

#include "utils.h"

namespace converter {
    class InlineParser {
    public:
        explicit InlineParser(
            const std::function<void(const Block&)>& open_callback,
            const std::function<void(std::string_view)>& fill_callback,
            const std::function<void()>& close_callback
            ) : open_callback_(open_callback), fill_callback_(fill_callback), close_callback_(close_callback) {
        }

        void ParseLine(std::string_view line);

    private:
        std::function<void(const Block&)> open_callback_;
        std::function<void(std::string_view)> fill_callback_;
        std::function<void()> close_callback_;
    };

}