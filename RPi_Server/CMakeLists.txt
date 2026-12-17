cmake_minimum_required(VERSION 3.16)
project(QuizServer VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(QUIZ_STATIC_RUNTIME "Link runtime libraries statically for standalone packages" OFF)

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
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(json googletest)

add_library(quiz_core
    src/Team.cpp
    src/QuizEngine.cpp
    src/QuestionBank.cpp
    src/ScoringStrategy.cpp
)
target_include_directories(quiz_core PUBLIC include)
target_link_libraries(quiz_core PUBLIC nlohmann_json::nlohmann_json)
if(MSVC)
    target_compile_options(quiz_core PRIVATE /W4)
else()
    target_compile_options(quiz_core PRIVATE -Wall -Wextra)
endif()

FetchContent_Declare(#LLM podpinanie biblioteki Crow do serwera quizowego
    asio
    GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
    GIT_TAG asio-1-30-2
    GIT_SHALLOW TRUE
)
FetchContent_GetProperties(asio)
if(NOT asio_POPULATED)
    FetchContent_Populate(asio)
endif()
set(ASIO_INCLUDE_DIR "${asio_SOURCE_DIR}/asio/include" CACHE PATH "" FORCE)

set(CROW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CROW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CROW_ENABLE_SSL OFF CACHE BOOL "" FORCE)
set(CROW_ENABLE_COMPRESSION OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    Crow
    GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
    GIT_TAG v1.2.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(Crow)

add_executable(quiz_server
    src/main.cpp
    src/QuizServer.cpp
)
target_link_libraries(quiz_server PRIVATE quiz_core Crow::Crow)
if(WIN32) #zabepieczenie przed błędem kompilacji na Windowsie + koniec LLM
    target_compile_definitions(quiz_server PRIVATE _WIN32_WINNT=0x0A00)
    target_link_libraries(quiz_server PRIVATE ws2_32 mswsock)
endif()
if(QUIZ_STATIC_RUNTIME AND MINGW)
    target_link_options(quiz_server PRIVATE -static)
endif()

enable_testing()
add_executable(quiz_tests
    tests/test_team.cpp
    tests/test_QuizEngine.cpp
    tests/test_QuestionBank.cpp
    tests/test_ScoringStrategy.cpp
)
target_link_libraries(quiz_tests PRIVATE quiz_core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(quiz_tests)
