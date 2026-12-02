#pragma once

#include <iostream>
#include <string>
#include <vector>

#include "utils.h"

namespace converter {
    class Renderer {
    public:
        explicit Renderer(std::ostream& output) : output_(output) {}

        void OpenDocument() const;

        void CloseDocument() const;

        void OpenBlock(BlockType type, const std::vector<std::string>& args);

        void PutContent(const std::string& content);

        void CloseBlock();

    private:
        void OpenList(BlockType type);

    private:
        std::ostream& output_;
        std::vector<std::string> opened_tags_;
        std::string last_closed_;
    };
}
