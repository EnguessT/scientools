cmake_minimum_required(VERSION 3.20)
project(scientools VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()


set(OSBits 32)
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(OSBits 64)
endif()

# output structure
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/${CMAKE_SYSTEM_NAME}${OSBits}/${CMAKE_BUILD_TYPE})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/${CMAKE_SYSTEM_NAME}${OSBits}/${CMAKE_BUILD_TYPE}/libs)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/${CMAKE_SYSTEM_NAME}${OSBits}/${CMAKE_BUILD_TYPE})

#packages dependencies
find_package(BLAS REQUIRED)

# Sources files
set (SOURCES 
  src/main.cpp
  src/operations.cpp
  include/token.hpp
  include/lexer.hpp
  include/parser.hpp
  include/matrix.hpp
  include/operations.hpp
  include/evaluation.hpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

# Include headers
target_include_directories(${PROJECT_NAME} PRIVATE include)

# Link libraries
target_link_libraries(${PROJECT_NAME} 
    PRIVATE 
    ${BLAS_LIBRARIES} 
    m
)

# build options
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic -Werror)
elseif(MSVC)
  target_compile_options(${PROJECT_NAME} PRIVATE /W4 /permissive- /EHsc)
endif()

