# ᛝ
cmake_minimum_required(VERSION 3.20)

project(test_task
    VERSION 0.0.1
    DESCRIPTION "Test task project"
    LANGUAGES CXX
)

#-----------------------------------------------------------------------------------------------------------------------------------------
# General options
#-----------------------------------------------------------------------------------------------------------------------------------------

option(TT_BUILD_TESTS "Enable build unit tests" OFF)

if(NOT DEFINED CMAKE_BUIDL_TYPE AND NOT DEFINED CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRING "Debug" "Release" "MinSizeRel" "RelWithDebInfo")
endif()

set(MAIN_TARGET_NAME "${PROJECT_NAME}")
set(SOURCE_TARGET_NAME "log_finder")
add_custom_target(${MAIN_TARGET_NAME})

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

include(3rdparty)

message(STATUS "target:${MAIN_TARGET_NAME} option TT_BUILD_TESTS=${TT_BUILD_TESTS}")

# other options

#-----------------------------------------------------------------------------------------------------------------------------------------
# Dependencies
#-----------------------------------------------------------------------------------------------------------------------------------------

set(${MAIN_TARGET_NAME}_dependencies
    ${SOURCE_TARGET_NAME}
)

if(TT_BUILD_TESTS)
    list(APPEND
        ${MAIN_TARGET_NAME}_dependencies
        tests
    )
endif()

add_dependencies(${MAIN_TARGET_NAME}
    ${${MAIN_TARGET_NAME}_dependencies}
)

# other dependencies

#------------------------------------------------------------------------------------------------------------------------------------------
# Sources
#------------------------------------------------------------------------------------------------------------------------------------------

# other source

#------------------------------------------------------------------------------------------------------------------------------------------
# Target
#------------------------------------------------------------------------------------------------------------------------------------------

add_subdirectory(source)

if(TT_BUILD_TESTS)
    message(STATUS "Tests add to build")
    add_subdirectory(tests)
    enable_testing()
endif()
