cmake_minimum_required(VERSION 3.20)
project(Supernova LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# LLVM 18
find_package(LLVM CONFIG REQUIRED)
separate_arguments(LLVM_DEFINITIONS_LIST NATIVE_COMMAND ${LLVM_DEFINITIONS})
llvm_map_components_to_libnames(LLVM_LIBS
   core support orcjit native passes irreader asmprinter mc target 
)

# LUA 
find_package(unofficial-lua CONFIG QUIET)
if(TARGET lua)
    set(SUPERNOVA_LUA_TARGET lua)
else()
    find_package(Lua REQUIRED)
    add_library(supernova_lua INTERFACE)
    target_include_directories(supernova_lua INTERFACE ${LUA_INCLUDE_DIR})
    target_link_libraries(supernova_lua INTERFACE ${LUA_LIBRARIES})
    set(SUPERNOVA_LUA_TARGET supernova_lua)
endif()

# ANTLR4
set(ANTLR4_ROOT "" CACHE PATH "Path to ANTLR4 C++ runtime root")
find_package(antlr4-runtime CONFIG QUIET)
if(TARGET antlr4_static)
    set(SUPERNOVA_ANTLR4_TARGET antlr4_static)
    set(SUPERNOVA_ANTLR4_STATIC ON)
elseif(TARGET antlr4_shared)
    set(SUPERNOVA_ANTLR4_TARGET antlr4_shared)
else()
    if(NOT ANTLR4_ROOT)
        message(FATAL_ERROR "ANTLR4 C++ runtime not found. Install antlr4-runtime or pass -DANTLR4_ROOT=<path>.")
    endif()

    find_path(ANTLR4_INCLUDE_DIR
        NAMES ParserRuleContext.h
        PATHS "${ANTLR4_ROOT}/src" "${ANTLR4_ROOT}/include/antlr4-runtime"
        NO_DEFAULT_PATH
    )
    find_library(ANTLR4_LIB_RELEASE
        NAMES antlr4-runtime antlr4-runtime-static
        PATHS "${ANTLR4_ROOT}/bin/vs-2022/x64/Release Static" "${ANTLR4_ROOT}/lib" "${ANTLR4_ROOT}/dist"
        NO_DEFAULT_PATH
    )
    find_library(ANTLR4_LIB_DEBUG
        NAMES antlr4-runtime antlr4-runtime-static
        PATHS "${ANTLR4_ROOT}/bin/vs-2022/x64/Debug Static" "${ANTLR4_ROOT}/debug/lib" "${ANTLR4_ROOT}/lib"
        NO_DEFAULT_PATH
    )

    if(NOT ANTLR4_INCLUDE_DIR OR (NOT ANTLR4_LIB_RELEASE AND NOT ANTLR4_LIB_DEBUG))
        message(FATAL_ERROR "Could not find ANTLR4 headers or libraries under ANTLR4_ROOT=${ANTLR4_ROOT}")
    endif()

    add_library(supernova_antlr4 STATIC IMPORTED)
    set_target_properties(supernova_antlr4 PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${ANTLR4_INCLUDE_DIR}"
        INTERFACE_COMPILE_DEFINITIONS "ANTLR4CPP_STATIC"
    )
    if(ANTLR4_LIB_RELEASE)
        set_target_properties(supernova_antlr4 PROPERTIES
            IMPORTED_LOCATION "${ANTLR4_LIB_RELEASE}"
            IMPORTED_LOCATION_RELEASE "${ANTLR4_LIB_RELEASE}"
        )
    endif()
    if(ANTLR4_LIB_DEBUG)
        set_target_properties(supernova_antlr4 PROPERTIES
            IMPORTED_LOCATION_DEBUG "${ANTLR4_LIB_DEBUG}"
        )
        if(NOT ANTLR4_LIB_RELEASE)
            set_target_properties(supernova_antlr4 PROPERTIES
                IMPORTED_LOCATION "${ANTLR4_LIB_DEBUG}"
            )
        endif()
    endif()

    set(SUPERNOVA_ANTLR4_TARGET supernova_antlr4)
endif()

add_executable(supernova src/main.cpp)

target_include_directories(supernova PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_include_directories(supernova SYSTEM PRIVATE
    ${LLVM_INCLUDE_DIRS}
)

target_compile_definitions(supernova PRIVATE ${LLVM_DEFINITIONS_LIST})

if(SUPERNOVA_ANTLR4_STATIC)
    target_compile_definitions(supernova PRIVATE ANTLR4CPP_STATIC)
endif()

target_link_libraries(supernova PRIVATE 
    ${LLVM_LIBS}
    ${SUPERNOVA_LUA_TARGET}
    ${SUPERNOVA_ANTLR4_TARGET}
)

if(WIN32)
    target_compile_definitions(supernova PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
    target_link_libraries(supernova PRIVATE psapi)
endif()

if(MSVC)
    target_compile_options(supernova PRIVATE
        /bigobj
        $<$<CONFIG:Release>:/arch:AVX2>
        /external:W0
    )
endif()