cmake_minimum_required(VERSION 3.30)

# Import CMake modules
include(cmake/MysticImportCMake.cmake)
mystic_import_cmake()

# Banner
include(MysticAsciiBanner)
mystic_ascii_banner("Demo: Log Parser")

# Project Configuration
include(MysticProject)
mystic_project()
project(${DEMOLOGPARSER_PROJECT_ARGUMENTS})

# Setup Options
include(MysticSetupOptions)
mystic_setup_options()
mystic_setup_third_party_options()

# Extra Configuration
set(DEMOLOGPARSER_BACKEND "basic" CACHE STRING "Backend to use for the log parser")
set_property(CACHE DEMOLOGPARSER_BACKEND PROPERTY STRINGS "basic" "optimized")

# Setup Dependencies
include(MysticDependency)
mystic_generate_dependencies()

# Target
add_executable(demo_log_parser)

# File Groups
file(GLOB_RECURSE HEADER_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/source/*.hpp")
file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

# Compilation Units
target_sources(demo_log_parser
  PUBLIC
    ${HEADER_FILES}
  PRIVATE
    ${SOURCE_FILES}
)

# Compile Options
include(MysticCompileOptions)
mystic_compile_options(demo_log_parser)

# Define LOG_PARSER_BACKEND macro based on the selected backend
if(DEMOLOGPARSER_BACKEND STREQUAL "basic")
    target_compile_definitions(demo_log_parser PRIVATE LOG_PARSER_BACKEND_BASIC)
elseif(DEMOLOGPARSER_BACKEND STREQUAL "optimized")
    target_compile_definitions(demo_log_parser PRIVATE LOG_PARSER_BACKEND_OPTIMIZED)
else()
    message(FATAL_ERROR "Unknown backend specified: ${DEMOLOGPARSER_BACKEND}. Valid options are 'basic' or 'optimized'.")
endif()

# Linting
include(MysticLint)
mystic_lint(demo_log_parser)
