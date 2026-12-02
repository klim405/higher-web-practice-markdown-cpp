#pragma once

#include "utils.h"

#include<iostream>

namespace converter {
    class Renderer {
    public:
        explicit Renderer(std::ostream& os) : os_(os) {}

        void OpenBlock(const Block& block);

        void AddContent(std::string_view content);

        void CloseBlock();

    private:
        std::ostream& os_;
        std::stack<std::string> opened_tags;
    };
}
