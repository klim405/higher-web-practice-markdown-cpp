#include "utils.h"

#include "inline_parser.h"
#include "renderer.h"
#include "scanner.h"


namespace converter {
    void ConvertMarkdownToHTML(std::istream& is, std::ostream& os) {
        Scanner scanner(is);
        Renderer renderer(os);
        renderer.OpenDocument();

        while (scanner.HasNextBlock()) {
            Block block = scanner.ReadNextBlock();
            renderer.OpenBlock(block.type, block.args);

            if (block.type == BlockType::ORDERED_LIST_ITEM || block.type == BlockType::UNORDERED_LIST_ITEM) {
                renderer.OpenBlock(BlockType::PARAGRAPH, {});
            }

            auto inline_blocks = ParseInline(block.content);

            for (const auto& inline_block : inline_blocks) {
                if (inline_block.type == BlockType::TEXT) {
                    renderer.PutContent(block.content);
                    continue;
                }
                renderer.OpenBlock(inline_block.type, {inline_block.url});
                renderer.PutContent(inline_block.content);
                renderer.CloseBlock();
            }

            if (block.type == BlockType::ORDERED_LIST_ITEM || block.type == BlockType::UNORDERED_LIST_ITEM) {
                renderer.CloseBlock();
            }

            renderer.CloseBlock();
        }

        renderer.CloseDocument();
    }
}