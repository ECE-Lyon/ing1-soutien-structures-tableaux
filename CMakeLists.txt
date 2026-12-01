cmake_minimum_required(VERSION 3.10)
project(ToucheCoule C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
add_compile_options(-Wall)

# Le jeu : main.c + vos fonctions
add_executable(bataille src/main.c src/fonctions.c)

# Les tests automatiques : tests.c + vos fonctions
add_executable(tests tests/tests.c src/fonctions.c)
target_include_directories(tests PRIVATE src)
