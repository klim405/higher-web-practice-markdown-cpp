#pragma once

#include <string>
#include <vector>

#include "utils.h"

namespace converter {
    struct InlineBlock {
        BlockType type;
        std::string content;
        std::string url;
    };

    std::vector<InlineBlock> ParseInline(const std::string& input);
}
