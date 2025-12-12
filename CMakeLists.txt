cmake_minimum_required(VERSION 3.14)
project(star-wars-v)

if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS_RELEASE "-O3")

add_executable(star-wars-v src/main.cpp)

include_directories("${CMAKE_SOURCE_DIR}/include")

target_include_directories(star-wars-v PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/deps/taeto/include>
    $<INSTALL_INTERFACE:include>
)

add_subdirectory(deps/taeto)

target_link_libraries(star-wars-v PRIVATE Taeto)