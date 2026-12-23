cmake_minimum_required(VERSION 4.3) # don't touch lines 1-2
project(openPrism LANGUAGES CXX C)

# Uncomment the blow line, i.e., line 5 ->  (contd.)
# -> (contd.) if, using an external LSP/editor (Neovim, Vim, Helix, Emacs + clangd)
# set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---- Compiler identification ----
if(MSVC)
    set(COMPILER_KIND "MSVC")
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    set(COMPILER_KIND "Clang")
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set(COMPILER_KIND "GCC")
else()
    message(FATAL_ERROR "Unsupported compiler: ${CMAKE_CXX_COMPILER_ID}")
endif()
message(STATUS "Compiler: ${COMPILER_KIND} (${CMAKE_CXX_COMPILER})")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default build type when not supplied by a preset
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Build type" FORCE)
endif()

set(VENDORS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendors")
set(SHADERS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/shaders")
set(ASSETS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/assets")

# ---- Per-compiler flag translation helper ----
# Usage: add_flags(<target> <flags...>)  where flags are compiler-agnostic tokens
function(add_flags target)
    set(_gcc_clang "")
    set(_msvc "")
    foreach(flag IN LISTS ARGN)
        if(flag MATCHES "^-")
            list(APPEND _gcc_clang "${flag}")
        elseif(flag MATCHES "^/")
            list(APPEND _msvc "${flag}")
        else()
            if(flag STREQUAL "WERROR")
                list(APPEND _gcc_clang "-Werror")
                list(APPEND _msvc "/WX")
            elseif(flag STREQUAL "PEDANTIC")
                list(APPEND _gcc_clang "-Wpedantic")
                list(APPEND _msvc "/permissive-")
            elseif(flag STREQUAL "WALL")
                list(APPEND _gcc_clang "-Wall")
                list(APPEND _msvc "/W4")
            elseif(flag STREQUAL "WEXTRA")
                list(APPEND _gcc_clang "-Wextra")
            elseif(flag STREQUAL "O3")
                list(APPEND _gcc_clang "-O3")
                list(APPEND _msvc "/O2")
            elseif(flag STREQUAL "DEBUG")
                list(APPEND _gcc_clang "-g")
                list(APPEND _msvc "/Zi")
            else()
                message(WARNING "Unknown flag token: ${flag}")
            endif()
        endif()
    endforeach()

    if(COMPILER_KIND STREQUAL "MSVC")
        target_compile_options(${target} INTERFACE ${_msvc})
    else()
        target_compile_options(${target} INTERFACE ${_gcc_clang})
    endif()
endfunction()

# ================= GLAD (static from source) =================
add_library(glad STATIC
        "${VENDORS_DIR}/glad/src/glad.c"
)
target_include_directories(glad PUBLIC
        "${VENDORS_DIR}/glad/include"
)
target_compile_features(glad PUBLIC c_std_11)

# ================= GLFW (precompiled static, IMPORTED) =================
# Pick static archive per compiler; MinGW/Clang-on-Windows use lib-mingw-w64
if(MSVC)
    set(GLFW_STATIC_LIB "${VENDORS_DIR}/glfw/lib-vc2022/glfw3.lib")
else()
    set(GLFW_STATIC_LIB "${VENDORS_DIR}/glfw/lib-mingw-w64/libglfw3.a")
endif()

if(NOT EXISTS "${GLFW_STATIC_LIB}")
    message(FATAL_ERROR
            "GLFW static library not found: ${GLFW_STATIC_LIB}\n"
            "If this is a fresh clone, ensure vendors/ archives are tracked\n"
            "(git add -f vendors/glfw/...) and .gitignore negates *.a/*.lib under vendors/.")
endif()

add_library(glfw STATIC IMPORTED GLOBAL)
set_target_properties(glfw PROPERTIES
        IMPORTED_LOCATION "${GLFW_STATIC_LIB}"
        INTERFACE_INCLUDE_DIRECTORIES "${VENDORS_DIR}/glfw/include"
        INTERFACE_LINK_LIBRARIES "opengl32;gdi32;user32;shell32"
)

# ================= GLM (header-only) =================
# Your layout: vendors/glm/glm/*.hpp  -> include dir is vendors/glm
add_library(glm INTERFACE)
target_include_directories(glm INTERFACE "${VENDORS_DIR}/glm")

# ================= Compiler options interface =================
add_library(compiler_options INTERFACE)
add_flags(compiler_options
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion
)

# For MSVC, map of the same intent (add_flags handles tokens if you prefer):
# add_flags(compiler_options WALL WEXTRA PEDANTIC)

# ================= Static engine library =================
#file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
#        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
#        # "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
#)

add_library(engine STATIC
        src/mesh.cpp
        src/camera.cpp
        src/shader.cpp
)
target_include_directories(engine PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)
target_link_libraries(engine PUBLIC
        glfw
        glad
        glm
        opengl32
)
if(NOT MSVC)
    target_link_libraries(engine PUBLIC stdc++exp)
endif()
target_compile_definitions(engine PUBLIC
        SHADERS_DIR="${SHADERS_DIR}"
        ASSETS_DIR="${ASSETS_DIR}"
)
# Apply your interface flags to engine (and anything linking engine via PUBLIC)
target_link_libraries(engine PUBLIC compiler_options)

# ================= Executable =================
add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE engine)

# Static runtime for GCC/Clang on Windows (MSVC /MT is separate; see note)
if(NOT MSVC)
    target_link_options(${PROJECT_NAME} PRIVATE
            -static-libgcc
            -static-libstdc++
    )
endif()

# Copy shaders next to executable
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${SHADERS_DIR}"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders"
)