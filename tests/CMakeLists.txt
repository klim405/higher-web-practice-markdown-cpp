set(SOURCES
        tests.cpp
)

add_executable(run_tests ${SOURCES})

target_link_libraries(run_tests
        PRIVATE
        MarkdownConverter
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(run_tests)

file(COPY ${CMAKE_SOURCE_DIR}/tests/examples
        DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
