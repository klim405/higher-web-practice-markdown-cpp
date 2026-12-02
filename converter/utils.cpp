#include "utils.h"

#include "scanner.h"
#include "inline_parser.h"
#include "renderer.h"

#include <iostream>


namespace converter {
    void ConvertMarkDownToHtml(std::istream& is, std::ostream& os) {
        Renderer renderer(os);

        InlineParser parser(
            std::bind_front(&Renderer::OpenBlock, &renderer),
            std::bind_front(&Renderer::AddContent, &renderer),
            std::bind_front(&Renderer::CloseBlock, &renderer)
        );

        Scanner scanner(
        std::bind_front(&Renderer::OpenBlock, &renderer),
            [&](std::string_view content){
                parser.ParseLine(content);
            },
            std::bind_front(&Renderer::CloseBlock, &renderer)
            );

        scanner.Scan(is);
    }
}
