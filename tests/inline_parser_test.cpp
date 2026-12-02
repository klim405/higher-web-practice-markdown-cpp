#include <gtest/gtest.h>

#include <iostream>
#include <fstream>
#include <filesystem>
#include <sstream>
#include <string>

#include "inline_parser.h"

#include <regex>

#include "renderer.h"

// Объявление тестового класса RationalTest.
class ConverterTest : public ::testing::Test {};

// Тест для конструктора.
TEST(ConverterTest, CodeSpansTest) {
    namespace fs = std::filesystem;

    const fs::path path = "/Users/klim405/Desktop/ITMO/Code/CPP/higher-web-practice-markdown-cpp/tests/examples/inlines/code_spans";

    for (const auto& example : fs::directory_iterator(path)) {
        if (!example.is_regular_file()) {
            continue;
        }

        const fs::path& md_path = example.path();

        // Проверяем, что файл соответствует шаблону example_N.md
        const std::string filename = md_path.filename().string();

        if (!std::regex_match(filename, std::regex(R"(example_\d+\.md)"))) {
            continue;
        }

        // Формируем путь к соответствующему HTML
        fs::path html_path = md_path;
        html_path.replace_extension(".html");

        ASSERT_TRUE(fs::exists(html_path))
            << "HTML reference file not found: " << html_path;

        // Читаем Markdown
        std::ifstream md_file(md_path);
        ASSERT_TRUE(md_file.is_open())
            << "Cannot open Markdown file: " << md_path;

        // Конвертируем Markdown в HTML
        std::stringstream actual;
        converter::ConvertMarkDownToHtml(md_file, actual);

        // Читаем эталонный HTML
        std::ifstream html_file(html_path);
        ASSERT_TRUE(html_file.is_open())
            << "Cannot open HTML file: " << html_path;

        std::stringstream expected;
        expected << html_file.rdbuf();

        // Сравниваем результаты
        EXPECT_EQ(expected.str(), actual.str())
            << "Mismatch in example: " << filename;
    }
}

// Главная функция для запуска тестов.
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}