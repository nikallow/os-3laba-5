cmake_minimum_required(VERSION 4.3)
project(laba5 LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_RPATH_USE_ORIGIN ON)

option(ENABLE_SANITIZERS "Enable ASan and UBSan" OFF)

add_compile_definitions(_POSIX_C_SOURCE=200809L)
add_compile_options(-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion
    -Wshadow -Wformat=2 -Wstrict-prototypes -Wmissing-prototypes -Werror)

if(ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer
        -fno-sanitize-recover=all)
    add_link_options(-fsanitize=address,undefined)
endif()

add_library(impl1 SHARED src/impl1.c)
add_library(impl2 SHARED src/impl2.c)

add_executable(program1 src/program1.c src/cli.c)
target_link_libraries(program1 PRIVATE impl1)

add_executable(program2 src/program2.c src/cli.c)
target_link_libraries(program2 PRIVATE ${CMAKE_DL_LIBS})
add_dependencies(program2 impl1 impl2)
