#include <gtest/gtest.h>

#include "utils.h"

#include <fstream>
#include <sstream>
#include <string>


class MarkdownTest : public ::testing::Test {};

// Функция для чтения файла целиком.
std::string ReadFile(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

// Функция для проверки преобразования Markdown в HTML.
void CheckMarkdownFile(const std::string& test_name) {
    const std::string input_filename =
        "examples/" + test_name + ".md";

    const std::string expected_filename =
        "examples/" + test_name + ".html";

    // Открываем входной Markdown-файл.
    std::ifstream input(input_filename);
    ASSERT_TRUE(input.is_open())
        << "Cannot open input file: " << input_filename;

    // Получаем ожидаемый результат.
    std::string expected;

    try {
        expected = ReadFile(expected_filename);
    } catch (const std::exception& e) {
        FAIL() << e.what();
    }

    // Выполняем преобразование Markdown в HTML.
    std::stringstream output;
    converter::ConvertMarkdownToHTML(input, output);

    // Сравниваем фактический результат с эталонным.
    EXPECT_EQ(output.str(), expected)
        << "Markdown conversion failed for: " << test_name;
}

// Тест для заголовков (#, ##, ###).
TEST_F(MarkdownTest, HeadersTest) {
    CheckMarkdownFile("headers");
}

// Тест для смешанных списков и пустых строк между блоками.
TEST_F(MarkdownTest, ListsTest) {
    CheckMarkdownFile("lists");
}

// Тест для комбинаций инлайн-элементов.
TEST_F(MarkdownTest, InlineFormattingTest) {
    CheckMarkdownFile("inline");
}

// Тест для экранирования специальных символов.
TEST_F(MarkdownTest, EscapingTest) {
    CheckMarkdownFile("escaping");
}

// Тест для ссылок и некорректных ссылок.
TEST_F(MarkdownTest, LinksTest) {
    CheckMarkdownFile("links");
}

// Тест для объединения строк в один параграф.
TEST_F(MarkdownTest, ParagraphsTest) {
    CheckMarkdownFile("paragraphs");
}

// Тест для пустого Markdown-файла.
TEST_F(MarkdownTest, EmptyFileTest) {
    CheckMarkdownFile("empty");
}

// Тест для файла, содержащего пробелы и пустые строки.
TEST_F(MarkdownTest, SpacesTest) {
    CheckMarkdownFile("spaces");
}

// Главная функция для запуска тестов.
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
