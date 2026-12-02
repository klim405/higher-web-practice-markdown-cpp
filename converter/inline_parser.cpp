#include "inline_parser.h"

#include <string>
#include <vector>

namespace converter {
    struct StackEntry {
        std::string marker;
        size_t outputPos;
        std::string buffer;
    };

    static void FlushBuffer(std::string& buffer, std::vector<InlineBlock>& output) {
        if (!buffer.empty()) {
            output.push_back({BlockType::TEXT, buffer, ""});
            buffer.clear();
        }
    }

    static std::string CollectContent(std::vector<InlineBlock>& output, size_t fromPos) {
        std::string result;
        for (size_t j = fromPos; j < output.size(); ++j) {
            result += output[j].content;
        }
        output.erase(output.begin() + static_cast<long>(fromPos), output.end());
        return result;
    }

    std::vector<InlineBlock> ParseInline(const std::string& s) {
        std::vector<InlineBlock> output;
        std::vector<StackEntry> stack;
        std::string buffer;
        bool escape_active = false;

        auto handleMarker = [&](const std::string& marker, BlockType type) {
            FlushBuffer(buffer, output);
            if (!stack.empty() && stack.back().marker == marker) {
                std::string content = CollectContent(output, stack.back().outputPos);
                output.push_back({type, content, ""});
                stack.pop_back();
            } else {
                stack.push_back({marker, output.size(), ""});
            }
        };

        size_t i = 0;
        while (i < s.size()) {
            char c = s[i];

            if (escape_active) {
                buffer += c;
                escape_active = false;
                ++i;
                continue;
            }

            if (c == '\\') {
                escape_active = true;
                ++i;
                continue;
            }

            if (!stack.empty() && stack.back().marker == "`") {
                if (c == '`') {
                    handleMarker("`", BlockType::INLINE_CODE);
                } else {
                    buffer += c;
                }
                ++i;
                continue;
            }

            if (c == '`') {
                handleMarker("`", BlockType::INLINE_CODE);
                ++i;
                continue;
            }

            if (c == '*' && i + 1 < s.size() && s[i + 1] == '*') {
                handleMarker("**", BlockType::STRONG);
                i += 2;
                continue;
            }

            if (c == '*') {
                handleMarker("*", BlockType::EMPHASIS);
                ++i;
                continue;
            }

            if (c == '[') {
                FlushBuffer(buffer, output);
                stack.push_back({"[", output.size(), ""});
                ++i;
                continue;
            }

            if (c == ']' && !stack.empty() && stack.back().marker == "[") {
                if (i + 1 < s.size() && s[i + 1] == '(') {
                    size_t closeP = s.find(')', i + 2);
                    if (closeP != std::string::npos) {
                        FlushBuffer(buffer, output);
                        std::string linkText = CollectContent(output, stack.back().outputPos);
                        std::string url = s.substr(i + 2, closeP - (i + 2));
                        output.push_back({BlockType::LINK, linkText, url});
                        stack.pop_back();
                        i = closeP + 1;
                        continue;
                    }
                }
                buffer += c;
                ++i;
                continue;
            }

            buffer += c;
            ++i;
        }

        FlushBuffer(buffer, output);

        while (!stack.empty()) {
            StackEntry entry = stack.back();
            stack.pop_back();

            output.insert(output.begin() + static_cast<long>(entry.outputPos),
                          {BlockType::TEXT, entry.marker, ""});

            for (auto& se : stack) {
                if (se.outputPos >= entry.outputPos) {
                    ++se.outputPos;
                }
            }
        }

        return output;
    }
}
