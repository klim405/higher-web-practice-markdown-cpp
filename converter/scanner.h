#pragma once

#include <iostream>
#include <optional>
#include <queue>

#include "utils.h"

namespace converter {
    struct Block {
        BlockType type;
        std::string content;
        std::vector<std::string> args;
    };

    class Scanner {
    public:
        explicit Scanner(std::istream& input) : input_(input) {}

        std::optional<Block> ReadNextBlock();

    private:
        std::istream& input_;
        std::queue<Block> processed_blocks_;

        Block PopBlock();
    };

}
