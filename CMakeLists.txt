cmake_minimum_required(VERSION 3.16)
project(compilers C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
# Programs always go directly into build/ (Visual Studio would use build/Debug/)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY $<1:${CMAKE_BINARY_DIR}>)
add_compile_options(-Wall)

# Any module can be included from the top folder, e.g. #include "p1_preprocessor/src/name.h"
include_directories(${CMAKE_SOURCE_DIR})

# Builds all the .c files of a folder as one library. The other arguments are
# the libraries its modules can use. A folder with no .c files adds nothing.
function(add_modules library folder)
  file(GLOB_RECURSE sources CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/${folder}/*.c)
  if(sources)
    add_library(${library} STATIC ${sources})
    target_link_libraries(${library} PUBLIC ${ARGN})
  else()
    add_library(${library} INTERFACE)
    target_link_libraries(${library} INTERFACE ${ARGN})
  endif()
endfunction()

add_modules(shared_modules shared)
add_modules(p0_modules p0_sample/src)
add_modules(p1_modules p1_preprocessor/src shared_modules)
add_modules(p2_modules p2_scanner/src p1_modules)
add_modules(p3_modules p3_parser/src p2_modules)

# Programs
add_executable(replace p0_sample/main.c)
target_link_libraries(replace p0_modules)

add_executable(preprocessor p1_preprocessor/main.c)
target_link_libraries(preprocessor p1_modules)

add_executable(scanner p2_scanner/main.c)
target_link_libraries(scanner p2_modules)

add_executable(parser p3_parser/main.c)
target_link_libraries(parser p3_modules)

add_executable(compiler p4_compiler/main.c)
target_link_libraries(compiler p3_modules)
