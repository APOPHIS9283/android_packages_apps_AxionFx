cmake_minimum_required(VERSION 3.22.1)
project("axionfx")

file(GLOB_RECURSE SRC_FILES "*.cpp")
add_library(axionfx SHARED ${SRC_FILES})

find_library(log-lib log)
find_library(binder-ndk-lib binder_ndk)

target_include_directories(axionfx PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/effects
)

target_link_libraries(axionfx
    ${log-lib}
    ${binder-ndk-lib}
)
