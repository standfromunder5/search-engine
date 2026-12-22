cmake_minimum_required(VERSION 3.14)
set(CMAKE_POLICY_VERSION_MINIMUM 3.14)
project(search-engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(json GIT_REPOSITORY https://github.com/nlohmann/json.git GIT_TAG v3.11.3)
FetchContent_Declare(rapidcsv GIT_REPOSITORY https://github.com/d99kris/rapidcsv.git GIT_TAG v8.84)
FetchContent_Declare(OpenXLSX GIT_REPOSITORY https://github.com/troldal/OpenXLSX.git GIT_TAG master)
FetchContent_Declare(rapidfuzz GIT_REPOSITORY https://github.com/rapidfuzz/rapidfuzz-cpp.git GIT_TAG v3.3.2)
FetchContent_Declare(googletest GIT_REPOSITORY https://github.com/google/googletest.git GIT_TAG v1.15.2)

set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(OPENXLSX_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(OPENXLSX_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(OPENXLSX_BUILD_BENCHMARKS OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(json rapidcsv OpenXLSX rapidfuzz googletest)

add_library(search_lib
    src/document-reader.cpp
    src/document.cpp
    src/tokenizer.cpp
    src/relevance.cpp
    src/spellchecker.cpp
    src/output.cpp
    src/ranking.cpp
)

target_include_directories(search_lib
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE ${rapidcsv_SOURCE_DIR}/src
)
target_compile_options(search_lib PRIVATE -Wall -Wextra)
target_link_libraries(search_lib
    PUBLIC nlohmann_json::nlohmann_json
    PRIVATE OpenXLSX::OpenXLSX rapidfuzz::rapidfuzz
)

add_executable(search apps/main.cpp)
target_link_libraries(search PRIVATE search_lib)
target_compile_options(search PRIVATE -Wall -Wextra)

enable_testing()
add_executable(search_tests
    # tests/test_document.cpp
    # tests/test_document_reader.cpp
    # tests/test_output.cpp
    # tests/test_ranking.cpp
    # tests/test_relevance.cpp
    # tests/test_spellchecker.cpp
    tests/test_tokenizer.cpp
)
target_link_libraries(search_tests PRIVATE search_lib GTest::gtest_main OpenXLSX::OpenXLSX)

include(GoogleTest)
gtest_discover_tests(search_tests)
