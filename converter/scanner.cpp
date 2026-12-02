#include "scanner.h"

#include <regex>

namespace converter {
    void Trim(std::string& line) {
        auto left = line.find_first_not_of(' ');
        auto right = line.find_last_not_of(' ');
        if (left == std::string::npos && right == std::string::npos) {
            line = "";
            return;
        }
        line = line.substr(left, right-left+1);
    }

    void RemoveUnnecessarySpaces(std::string& line) {
        const size_t pos = line.find_last_not_of(' ');
        const size_t spaces_in_the_end = pos == std::string::npos ? 0 : line.size() - pos;
        line = std::regex_replace(line, std::regex("\\s+"), " ");
        Trim(line);
        if (spaces_in_the_end == 2) {
            line.push_back('\n');
        }
    }

    bool Check(const std::string& pattern, const std::string& line, std::smatch& matches) {
        const std::regex regex_pattern(pattern);
        return std::regex_match(line, matches, regex_pattern);
    }

    Block Scanner::PopBlock() {
        Block block = processed_blocks_.front();
        processed_blocks_.pop();
        return block;
    }

    std::optional<Block> Scanner::ReadNextBlock() {
        if (!processed_blocks_.empty()) {
            return PopBlock();
        }
        for (std::string line; getline(input_, line); ) {
            RemoveUnnecessarySpaces(line);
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
                    BlockType::UNORDERED_LIST_ITEM,
                    results.str(2),
                    {}
                });
            } else {
                if (!processed_blocks_.empty() && processed_blocks_.back().type == BlockType::PARAGRAPH) {
                    if (!processed_blocks_.back().content.empty()) {
                        processed_blocks_.back().content += " ";
                    }
                    processed_blocks_.back().content += line;
                    continue;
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
        return std::nullopt;
    }
}
