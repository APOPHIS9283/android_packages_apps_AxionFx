cmake_minimum_required(VERSION 3.22.1)
project("axionfx")

# Use GLOB_RECURSE so subdirectories like native/effects/*.cpp are also compiled
file(GLOB_RECURSE SRC_FILES "*.cpp")
add_library(axionfx SHARED ${SRC_FILES})

find_library(log-lib log)
find_library(binder-ndk-lib binder_ndk)

target_include_directories(axionfx PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/effects
    # Add the path to phonon.h below once located in the repo, e.g.:
    # ${CMAKE_CURRENT_SOURCE_DIR}/../steamaudio/include
)

target_link_libraries(axionfx
    ${log-lib}
    ${binder-ndk-lib}
)
