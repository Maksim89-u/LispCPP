cmake_minimum_required(VERSION 3.30)
project(LispC++)


set(CMAKE_CXX_STANDARD 23)

add_executable(lisp 
src/main.cpp
src/expr.cpp
src/function.cpp
src/ast.cpp
src/tokenizer.cpp
src/types.cpp
src/error.cpp
)

target_compile_options(lisp PRIVATE
    $<$<CONFIG:Debug>:-O0>
)

target_include_directories(lisp PRIVATE include)
