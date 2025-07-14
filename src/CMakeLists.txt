cmake_minimum_required(VERSION 3.14)
project(S21Matrix)

# GoogleTest requires at least C++14
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# تحديد المعمارية بشكل صريح لـ Apple Silicon
if(APPLE AND CMAKE_SYSTEM_PROCESSOR MATCHES "arm64")
    set(CMAKE_OSX_ARCHITECTURES "arm64")
endif()

# استخدام إصدار أحدث من Google Test
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.2
)

# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()

# إنشاء مكتبة للكود الأساسي
add_library(s21matrix_lib s21_matrix_oop.cpp)

# إنشاء التطبيق التجريبي
add_executable(s21matrix_test test.cpp)

# ربط المكتبات
target_link_libraries(s21matrix_test 
    PRIVATE 
    s21matrix_lib
    gtest_main
    gtest
)

# في حالة macOS، إضافة مكتبة pthread إذا لزم الأمر
if(APPLE)
    find_package(Threads REQUIRED)
    target_link_libraries(s21matrix_test PRIVATE Threads::Threads)
endif()

include(GoogleTest)
gtest_discover_tests(s21matrix_test)