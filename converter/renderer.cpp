#include "renderer.h"

#include <regex>

namespace converter {
    void Renderer::OpenDocument() const {
        output_ << "<!DOCTYPE html>\n"
                   "<html lang=\"ru\">\n"
                   "<head>\n<meta charset=\"UTF-8\">\n"
                   "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
                   "<title>Markdown Converter</title>\n"
                   "<style>";
        output_ << "</style>\n</head>\n<body>";
        }

    void Renderer::CloseDocument() const {
        output_ << "</body>\n</html>";
    }

    std::string GetTagName(BlockType type) {
        switch (type) {
            case BlockType::HEADING:
                return "h";
            case BlockType::PARAGRAPH:
                return "p";
            case BlockType::ORDERED_LIST_ITEM:
            case BlockType::UNORDERED_LIST_ITEM:
                return "li";
            case BlockType::EMPHASIS:
                return "em";
            case BlockType::STRONG:
                return "strong";
            case BlockType::LINK:
                return "a";
            case BlockType::INLINE_CODE:
                return "code";
            default:
                return "unknown";
        }
    }

    std::string EscapeHtml(const std::string& input) {
        std::string result = input;

        result = std::regex_replace(result, std::regex("&"), "&amp;");
        result = std::regex_replace(result, std::regex("<"), "&lt;");
        result = std::regex_replace(result, std::regex(">"), "&gt;");
        result = std::regex_replace(result, std::regex("\""), "&quot;");

        return result;
    }

    void Renderer::OpenList(BlockType type) {
        if (opened_tags_.empty() || opened_tags_.back() != "ul" || opened_tags_.back() != "ol") {
            if (type == BlockType::ORDERED_LIST_ITEM) {
                opened_tags_.emplace_back("ol");
            } else {
                opened_tags_.emplace_back("ul");
            }
            output_ << '<' << opened_tags_.back() << '>';
        }
    }

    void Renderer::OpenBlock(BlockType type, const std::vector<std::string>& args) {
        // if (type == BlockType::ORDERED_LIST_ITEM || type == BlockType::UNORDERED_LIST_ITEM) {
        //     if (last_closed_ != "li") {
        //         OpenList(type);
        //     }
        // } else if (last_closed_ == "li") {
        //     CloseBlock();
        // }

        opened_tags_.emplace_back(GetTagName(type));
        if (type == BlockType::HEADING) {
            opened_tags_.back() += args[0];
        }
        if (type == BlockType::LINK) {
            output_ << '<' << opened_tags_.back() << " href=\"" << args[0] << '"' << '>';
        } else {
            output_ << '<' << opened_tags_.back() << '>';
        }
        output_ << std::flush; // todo: remoe
    }

    void Renderer::PutContent(const std::string& content) {
        output_ << EscapeHtml(content);
    }

    void Renderer::CloseBlock() {
        output_ << "</" << opened_tags_.back() << '>';
        last_closed_ = opened_tags_.back();
        opened_tags_.pop_back();
    }
}
