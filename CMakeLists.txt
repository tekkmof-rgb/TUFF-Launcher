cmake_minimum_required(VERSION 3.24)
project(TUFFControlCenter VERSION 0.6.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    Slint
    GIT_REPOSITORY https://github.com/slint-ui/slint.git
    GIT_TAG release/1
    SOURCE_SUBDIR api/cpp
)
FetchContent_MakeAvailable(Slint)

add_executable(TUFF WIN32 src/main.cpp)
target_link_libraries(TUFF PRIVATE Slint::Slint)
slint_target_sources(TUFF ui/main-window.slint)

if(WIN32)
    target_compile_definitions(TUFF PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
    target_link_libraries(TUFF PRIVATE shell32)
    add_custom_command(TARGET TUFF POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:TUFF>
            $<TARGET_FILE_DIR:TUFF>
        COMMAND_EXPAND_LISTS
    )
endif()
