cmake_minimum_required(VERSION 3.22.1)
project("axionfx")

file(GLOB_RECURSE SRC_FILES "*.cpp")
add_library(axionfx SHARED ${SRC_FILES})

find_library(log-lib log)
find_library(binder-ndk-lib binder_ndk)

# Tensor G4 (ARMv8.2+/ARMv9-A) DSP & LTO optimizations
target_compile_options(axionfx PRIVATE
    -O3
    -march=armv8.2-a+dotprod+fp16
    -ffast-math
    -fno-exceptions
    -fno-rtti
    -fvisibility=hidden
    -flto
)

target_link_options(axionfx PRIVATE
    -flto
    -Wl,--gc-sections
    -Wl,--strip-all
    -Wl,-z,max-page-size=16384
)

target_include_directories(axionfx PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/effects
)

target_link_libraries(axionfx
    ${log-lib}
    ${binder-ndk-lib}
)
