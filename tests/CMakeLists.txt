set(SOURCES
        inline_parser_test.cpp
)

add_executable(run_tests ${SOURCES})

target_link_libraries(run_tests
        PRIVATE
        MarkdownConverter
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(run_tests)
