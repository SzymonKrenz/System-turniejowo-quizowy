cmake_minimum_required(VERSION 3.16)
project(QuizServer LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(FetchContent)

FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(json googletest)

add_library(quiz_core 
src/Team.cpp
src/QuizEngine.cpp
src/QuestionBank.cpp
)
target_include_directories(quiz_core PUBLIC include)
target_link_libraries(quiz_core PUBLIC nlohmann_json::nlohmann_json)
target_compile_options(quiz_core PRIVATE -Wall -Wextra)

add_executable(quiz_server src/main.cpp)
target_link_libraries(quiz_server PRIVATE quiz_core)

enable_testing()
add_executable(quiz_tests tests/test_team.cpp)
target_link_libraries(quiz_tests PRIVATE quiz_core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(quiz_tests)



add_executable(quiz_engine tests/test_QuizEngine.cpp)
target_link_libraries(quiz_engine PRIVATE quiz_core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(quiz_engine)

add_executable(quiz_question_bank_tests tests/test_QuestionBank.cpp)
target_link_libraries(quiz_question_bank_tests PRIVATE quiz_core GTest::gtest_main)
gtest_discover_tests(quiz_question_bank_tests)