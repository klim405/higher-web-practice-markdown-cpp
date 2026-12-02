#include "scanner.h"

#include <regex>

namespace converter {

    bool Check(const std::string& pattern, const std::string& line, std::smatch& matches) {
        std::regex regex_pattern(pattern);
        return std::regex_match(line, matches, regex_pattern);
    }

    bool Scanner::HasNextBlock() const {
        return !processed_blocks_.empty() || input_.peek() != EOF;
    }

    Block Scanner::PopBlock() {
        Block block = processed_blocks_.front();
        processed_blocks_.pop();
        return block;
    }

    Block Scanner::ReadNextBlock() {
        if (!processed_blocks_.empty()) {
            return PopBlock();
        }
        for (std::string line; getline(input_, line); ) {
            if (line.empty()) {
                if (!processed_blocks_.empty()) {
                    return PopBlock();
                }
                continue;
            }

            std::smatch results;
            if (Check("^(#{1,3})\\s+(.*)$", line, results)) {
                std::string level = std::to_string(results.str(1).length());
                processed_blocks_.push({
                    BlockType::HEADING,
                    results.str(2),
                    {level}
                });
            } else if (Check("^([0-9]+)\\.\\s+(.*)$", line, results)) {
                processed_blocks_.push({
                    BlockType::ORDERED_LIST_ITEM,
                    results.str(2),
                    {results.str(1)}
                });
            } else if (Check("^(\\-|\\*)\\s+(.*)$", line, results)) {
                processed_blocks_.push({
                    BlockType::ORDERED_LIST_ITEM,
                    results.str(2),
                    {}
                });
            } else {
                if (!processed_blocks_.empty() && processed_blocks_.back().type == BlockType::PARAGRAPH) {
                    processed_blocks_.back().content += line;
                } else {
                    processed_blocks_.push({
                        BlockType::PARAGRAPH,
                        line,
                        {}
                    });
                    continue;
                }
            }
            return PopBlock();
        }
        if (!processed_blocks_.empty()) {
            return PopBlock();
        }
        return PopBlock();
    }
}
