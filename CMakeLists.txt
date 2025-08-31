cmake_minimum_required(VERSION 3.31)
project(tiny_library)

set(CMAKE_CXX_STANDARD 20)

add_executable(tiny_library src/main.cpp
        src/model/Book.cpp
        src/model/Book.h
        src/util/file_utils.cpp
        src/util/file_utils.h
        src/util/string_utils.cpp
        src/util/string_utils.h
        src/model/Library.cpp
        src/model/Library.h
        src/model/UserInterface.cpp
        src/model/UserInterface.h
        src/model/MenuOption.h
        src/model/BorrowStatus.h
        src/model/ReturnStatus.h
)
