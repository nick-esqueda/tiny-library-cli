cmake_minimum_required(VERSION 3.31)
project(tiny_library)

set(CMAKE_CXX_STANDARD 20)

add_executable(tiny_library src/main.cpp
        src/Book.cpp
        src/Book.h
        src/file_utils.cpp
        src/file_utils.h
        src/string_utils.cpp
        src/string_utils.h
        src/Library.cpp
        src/Library.h
        src/UserInterface.cpp
        src/UserInterface.h
        src/MenuOption.h
        src/BorrowStatus.h
)
