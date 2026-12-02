cmake_minimum_required(VERSION 3.20)

project(NoNotify_NG C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(D_CWD "${CMAKE_CURRENT_SOURCE_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${D_CWD}/build")

include_directories(SYSTEM "${D_PS5SDK}")
include_directories(SYSTEM "${D_PS5SDK}/include")

add_executable(NoNotify-NG source/main.c)
set_target_properties(NoNotify-NG PROPERTIES OUTPUT_NAME "NoNotify-NG.elf")

if(NOT CMAKE_C_COMPILER_ID MATCHES "[Cc]lang")
    message(FATAL_ERROR "NoNotify-NG must be built with Clang")
endif()

target_link_directories(NoNotify-NG PUBLIC "${D_PS5SDK}/lib")
target_link_libraries(NoNotify-NG PUBLIC ps5sdk_crt)
