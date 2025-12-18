cmake_minimum_required(VERSION 3.10)
project(Labs)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_COMPILER "/usr/local/bin/c++")
add_compile_definitions(_WIN32_WINNT=0x0A00)
add_compile_definitions(NOMINMAX)
add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
# Настройки компилятора
if(MSVC)
    add_compile_options(/std:c++latest /W4 /WX)
else()
    add_compile_options(-std=c++20 -Wall -Wextra -Werror -pedantic)
endif()

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.0
  TLS_VERIFY false
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Основная библиотека - собираем из src/
add_library(${CMAKE_PROJECT_NAME}_lib
  src/fixed_block_memory_resource.cpp
)

# Указываем пути к заголовочным файлам в include/
target_include_directories(${CMAKE_PROJECT_NAME}_lib PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Основное приложение (demo)
add_executable(${CMAKE_PROJECT_NAME}_exe src/demo.cpp)
target_link_libraries(${CMAKE_PROJECT_NAME}_exe PRIVATE ${CMAKE_PROJECT_NAME}_lib)
target_include_directories(${CMAKE_PROJECT_NAME}_exe PRIVATE 
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Тесты
enable_testing()

add_executable(tests test/tests1.cpp)
target_link_libraries(tests ${CMAKE_PROJECT_NAME}_lib gtest_main gtest)
target_include_directories(tests PRIVATE 
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${googletest_SOURCE_DIR}/googletest/include
  ${googletest_SOURCE_DIR}/googlemock/include
)

add_test(NAME LabsTests COMMAND tests)