cmake_minimum_required(VERSION 3.16)
project(expr_calculator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_library(expression_lib
    src/Expression.cpp
    src/Parser.cpp
)
target_include_directories(expression_lib PUBLIC include)

add_executable(expr_calculator src/main.cpp)
target_link_libraries(expr_calculator PRIVATE expression_lib)

enable_testing()
add_subdirectory(tests)
