#pragma once

#include <iostream>
#include <string>
#include <vector>

#include "utils.h"

namespace converter {
    class HTMLRenderer {
    public:
        explicit HTMLRenderer(std::ostream& output) : output_(output) {}

        void OpenDocument() const;

        void CloseDocument() const;

        void OpenTag(BlockType type, const std::vector<std::string>& args);

        void WriteTagBody(const std::string& content) const;

        void CloseTag();

    private:
        void PrintOpeningLiteral(const std::string& name, const std::string& args);
        void PrintClosingLiteral(const std::string& name);

        void OpenList(BlockType type);

    private:
        std::ostream& output_;
        std::vector<std::string> opened_tags_;
        std::string last_closed_;
    };
}
