# ᛝ
cmake_minimum_required(VERSION 3.20)

project(${SOURCE_TARGET_NAME}
    VERSION 0.0.1
    DESCRIPTION "simple finder pattern in logs"
    LANGUAGES CXX
)

#-----------------------------------------------------------------------------------------------------------------------------------------
# General options
#-----------------------------------------------------------------------------------------------------------------------------------------

if(NOT DEFINED CMAKE_BUILD_TYPE AND NOT DEFINED CMAKE_CONFIGURATION_TYPES)
	set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
	set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRING "Debug" "Release" "MinSizeRel" "RelWithDebInfo")
endif()

set(EXECUTABLE_TARGET_NAME ${SOURCE_TARGET_NAME})
add_executable(${SOURCE_TARGET_NAME})

set(DEFAULT_LOGS_PATH "./logs")
set(LOGS_PATH ${DEFAULT_LOGS_PATH})

if(DEFINED TT_LOGS_PATH)
    set(LOGS_PATH "${TT_LOGS_PATH}")
endif()

message(STATUS "target:${EXECUTABLE_TARGET_NAME} option LOGS_PATH=${LOGS_PATH}")

# other options

#-----------------------------------------------------------------------------------------------------------------------------------------
# Dependencies
#-----------------------------------------------------------------------------------------------------------------------------------------

# other dependencies

#------------------------------------------------------------------------------------------------------------------------------------------
# Sources
#------------------------------------------------------------------------------------------------------------------------------------------

set(${EXECUTABLE_TARGET_NAME}_source
    ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
)

# other sources

#------------------------------------------------------------------------------------------------------------------------------------------
# Target
#------------------------------------------------------------------------------------------------------------------------------------------

target_sources(${EXECUTABLE_TARGET_NAME}
    PRIVATE
        ${${EXECUTABLE_TARGET_NAME}_source}
)

target_compile_definitions(${EXECUTABLE_TARGET_NAME}
    PRIVATE
        LOGS_PATH="${LOGS_PATH}"
)

set(COMPILE_OPTIONS)
if(MSVC)
    list(APPEND
        COMPILE_OPTIONS
		/std:c++17
		/Zc:__cplusplus
		/bigobj
    )
else()
    list(APPEND
        COMPILE_OPTIONS
		-std=c++17
    )
endif()

target_compile_options(${EXECUTABLE_TARGET_NAME}
	PRIVATE
		${COMPILE_OPTIONS}
)

# target_link_options()

target_include_directories(${EXECUTABLE_TARGET_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

if(UNIX)
    target_link_libraries(${EXECUTABLE_TARGET_NAME} PRIVATE pthread)
endif()

set_target_properties(${EXECUTABLE_TARGET_NAME} PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}

    POSITION_INDEPENDENT_EXECUTABLE ON
)
