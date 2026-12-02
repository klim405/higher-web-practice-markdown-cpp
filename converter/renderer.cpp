#include "renderer.h"

namespace converter {

    std::string GetTagName(const Block& block) {
        switch (block.type) {
            case BlockType::ITALIC:
                return "em";
            case BlockType::BOLD:
                return "strong";
            case BlockType::LINK:
                return "a";
            case BlockType::ORDERED_LIST:
            case BlockType::UNORDERED_LIST:
                return "li";
            case BlockType::PARAGRAPH:
                return "p";
            case BlockType::HEADER:
                return "h" + block.args[0];
            case BlockType::INLINE_CODE:
                return "code";
        }
        return "";
    }


    void Renderer::OpenBlock(const Block& block) {
        if (block.type == BlockType::ORDERED_LIST && !opened_tags.empty() && opened_tags.top() != "ol") {
            opened_tags.emplace("ol");
            os_ << "<ol>";
        }
        if (block.type == BlockType::UNORDERED_LIST && !opened_tags.empty() && opened_tags.top() != "ul") {
            opened_tags.emplace("ul");
            os_ << "<ul>";
        }

        opened_tags.emplace(GetTagName(block));
        os_ << '<' << opened_tags.top();
        if (block.type == BlockType::LINK) {
            os_ << " href=\"" << block.args[0] << '"';
        }
        os_ << '>';
    }

    void Renderer::AddContent(std::string_view content) {
        // todo: Преобразование спец символов типа "
        os_ << content;
    }

    void Renderer::CloseBlock() {
        if (opened_tags.top() == "ol" || opened_tags.top() == "ul") {
            os_ << "</" << opened_tags.top() << '>';
            opened_tags.pop();
        }
        os_ << "</" << opened_tags.top() << '>';
        opened_tags.pop();
    }

}