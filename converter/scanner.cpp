#include "scanner.h"

#include <algorithm>
#include <regex>

#define MAX_HEADER_LEVEL 3
#define MAX_DIGITS_IN_LIST_ELEM 10

namespace converter {

    std::string_view RemoveSpaces(std::string_view string, size_t max_count) {
        const auto pos = string.find_first_not_of(' ');
        if (pos != std::string_view::npos) {
            string.remove_prefix(std::min({pos, max_count - 1, string.size()}));
        }
        return string;
    }

    size_t CalculateFirstSpaces(std::string_view string) {
        const auto pos = string.find_first_not_of(' ');
        if (pos == std::string_view::npos) {
            return 0;
        }
        return string.size() - pos + 1;
    }

    // prefix, type
    std::tuple<std::string_view, BlockType> TruncPrefix(std::string_view line) {
        line = RemoveSpaces(line, 3);

        if (line.starts_with('#')) {
            if (const auto pos = line.find_first_not_of('#'); pos < MAX_HEADER_LEVEL) {
                line.remove_prefix(pos + 1);
                return {line, BlockType::HEADER};
            }
        }

        if (line.size() > 3) {
            size_t counter = 0;
            for (auto ch: line) {
                if (std::isdigit(ch) && counter <= MAX_DIGITS_IN_LIST_ELEM) {
                    ++counter;
                } else {
                    break;
                }
            }
            if (counter < MAX_DIGITS_IN_LIST_ELEM && line.size() >= counter + 2 && line.substr(counter - 1, 2) == ". ") {
                line.remove_prefix(counter + 2);
                return {line, BlockType::ORDERED_LIST};
            }
        }

        if (line.starts_with("- ")) {
            line.remove_prefix(2);
            return {line, BlockType::UNORDERED_LIST};
        }

        if (line.starts_with('>')) {
            if (line.starts_with("> ")) {
                line.remove_prefix(2);
            } else {
                line.remove_prefix(1);
            }
            return {line, BlockType::QUOTE};
        }

        return {line, BlockType::PARAGRAPH};
    }


    void Scanner::Scan(std::istream& is) {
        std::optional<Block> opened_leaf = std::nullopt;
        for (std::string line; getline(is, line); ) {
            auto [sufix, type] = TruncPrefix(line);
            if (type == BlockType::PARAGRAPH) {
                if (opened_leaf.has_value() && opened_leaf->type == type) {
                    opened_leaf->content += sufix;
                } else {
                    // todo: close
                    opened_leaf = {type, std::string(sufix), {}};
                }
            } else if (type = ) {

            }
        }
    }

}
