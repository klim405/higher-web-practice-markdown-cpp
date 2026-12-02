#pragma once

#include<vector>
#include<string>

namespace converter {

    enum class BlockType {
        HEADING,
        PARAGRAPH,
        ORDERED_LIST_ITEM,
        UNORDERED_LIST_ITEM,

        TEXT,
        EMPHASIS,
        STRONG,
        INLINE_CODE,
        LINK
    };

    void ConvertMarkdownToHTML(std::istream& is, std::ostream& os);
}