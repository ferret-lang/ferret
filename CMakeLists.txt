cmake_minimum_required(VERSION 4.2)

project(flc
  VERSION 0.0.1
  LANGUAGES C
)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(flc
  src/main.c
  src/utils/arena.c
  src/utils/fs.c
  src/utils/string.c
  src/lexer.c
)

target_include_directories(flc PRIVATE
  ${PROJECT_SOURCE_DIR}/include
)
