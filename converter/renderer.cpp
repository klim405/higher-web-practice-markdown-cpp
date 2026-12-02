#include "renderer.h"

#include <regex>

namespace converter {
    void HTMLRenderer::OpenDocument() const {
        output_ << "<!DOCTYPE html>\n"
                   "<html lang=\"ru\">\n"
                   "<head>\n<meta charset=\"UTF-8\">\n"
                   "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
                   "<title>Markdown Converter</title>\n"
                   "<style>";
        output_ << "</style>\n</head>\n<body>";
        }

    void HTMLRenderer::CloseDocument() const {
        output_ << "\n</body>\n</html>";
    }

    std::string GetListTagName(BlockType type) {
        switch (type) {
            case BlockType::ORDERED_LIST_ITEM:
                return "ol";
            case BlockType::UNORDERED_LIST_ITEM:
                return "ul";
            default:
                return "div";
        }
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

    void HTMLRenderer::OpenList(BlockType type) {
        const auto list_tag = GetListTagName(type);
        if (!opened_tags_.empty() && (opened_tags_.back() == "ol" || opened_tags_.back() == "ul")) {
            if (opened_tags_.back() != list_tag) {
                CloseTag();
            } else {
                return;
            }
        }
        opened_tags_.push_back(list_tag);
        PrintOpeningLiteral(opened_tags_.back(), "");
    }

    void HTMLRenderer::OpenTag(BlockType type, const std::vector<std::string>& args) {
        if (type == BlockType::ORDERED_LIST_ITEM || type == BlockType::UNORDERED_LIST_ITEM) {
            OpenList(type);
        } else if (last_closed_ == "li") {
            CloseTag();
        }

        std::string tag_args;
        opened_tags_.emplace_back(GetTagName(type));
        if (type == BlockType::HEADING) {
            opened_tags_.back() += args[0];
        }
        if (type == BlockType::LINK) {
            tag_args = "href=\"" + args[0] + '"';
        }

        PrintOpeningLiteral(opened_tags_.back(), tag_args);
    }

    void HTMLRenderer::WriteTagBody(const std::string& content) const {
        output_ << EscapeHtml(content);
    }

    void HTMLRenderer::CloseTag() {
        PrintClosingLiteral(opened_tags_.back());
        last_closed_ = opened_tags_.back();
        opened_tags_.pop_back();
    }


    void HTMLRenderer::PrintOpeningLiteral(const std::string& name, const std::string& args ) {
        if (opened_tags_.size() == 1) {
            output_ << "\n    ";
        }
        output_ << '<' << name;
        if (!args.empty()) {
            output_ << " " << args;
        }
        output_ << ">";
    }

    void HTMLRenderer::PrintClosingLiteral(const std::string& name) {
        output_ << "</" << name << ">";
    }
}
