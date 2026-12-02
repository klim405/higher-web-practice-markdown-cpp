#include "utils.h"

#include "inline_parser.h"
#include "renderer.h"
#include "scanner.h"


namespace converter {
    void ConvertMarkdownToHTML(std::istream& is, std::ostream& os) {
        Scanner scanner(is);
        HTMLRenderer renderer(os);
        renderer.OpenDocument();

        for (auto block = scanner.ReadNextBlock(); block.has_value(); block = scanner.ReadNextBlock()) {
            renderer.OpenTag(block->type, block->args);

            if (block->type == BlockType::ORDERED_LIST_ITEM || block->type == BlockType::UNORDERED_LIST_ITEM) {
                renderer.OpenTag(BlockType::PARAGRAPH, {});
            }

            auto inline_blocks = ParseInline(block->content);

            for (const auto& inline_block : inline_blocks) {
                if (inline_block.type == BlockType::TEXT) {
                    renderer.WriteTagBody(inline_block.content);
                    continue;
                }
                renderer.OpenTag(inline_block.type, {inline_block.url});
                renderer.WriteTagBody(inline_block.content);
                renderer.CloseTag();
            }

            if (block->type == BlockType::ORDERED_LIST_ITEM || block->type == BlockType::UNORDERED_LIST_ITEM) {
                renderer.CloseTag();
            }

            renderer.CloseTag();
        }

        renderer.CloseDocument();
    }
}