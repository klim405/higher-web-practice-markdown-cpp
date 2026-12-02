#pragma once

#include<vector>
#include<string_view>

namespace converter {
    enum class BlockType {
        // Блочные элементы
        QUOTE,
        HEADER,
        ORDERED_LIST,
        UNORDERED_LIST,
        PARAGRAPH,

        // Инлайн-элементы
        BOLD,
        ITALIC,
        LINK,
        INLINE_CODE,
    };

    struct Block {
        BlockType type;
        std::string content;
        std::vector<std::string> args;
    };

    void ConvertMarkDownToHtml(std::istream& is, std::ostream& os);
}