cmake_minimum_required(VERSION 3.25)
project(MarkdownToHTML)

set(CMAKE_CXX_STANDARD 20)

set(SOURCES
        main.cpp
)

add_subdirectory(converter)
include_directories(converter)

add_executable(MarkdownToHTML ${SOURCES})

target_link_libraries(
        MarkdownToHTML
        PRIVATE
        MarkdownConverter
)

option(BUILD_TESTING "Build unit tests" ON)

if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(
            googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_subdirectory(tests)
endif()
