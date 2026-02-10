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

set(DEFAULT_LOGS_COUNT 20)
set(LOGS_COUNT ${DEFAULT_LOGS_COUNT})

set(DEFAULT_SEARCH_PATTERN "Startup: MetaTrader 4 Server 4.00")
set(SEARCH_PATTERN ${DEFAULT_SEARCH_PATTERN})

if(DEFINED TT_LOGS_PATH)
    set(LOGS_PATH "${TT_LOGS_PATH}")
endif()

if(DEFINED TT_LOGS_COUNT)
    set(LOGS_COUNT ${TT_LOGS_COUNT})
endif()

if(DEFINED TT_SEARCH_PATTERN)
    set(SEARCH_PATTERN ${TT_PATTERN})
endif()

message(STATUS "target:${EXECUTABLE_TARGET_NAME} option LOGS_PATH=${LOGS_PATH}")
message(STATUS "target:${EXECUTABLE_TARGET_NAME} option LOGS_COUNT=${LOGS_COUNT}")
message(STATUS "target:${EXECUTABLE_TARGET_NAME} option SEARCH_PATTERN=${SEARCH_PATTERN}")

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
    ${CMAKE_CURRENT_SOURCE_DIR}/error.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/task.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/worker.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/settings/cli_options_parser.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/settings/options_validator.cpp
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
        LOGS_COUNT=${LOGS_COUNT}
        SEARCH_PATTERN="${SEARCH_PATTERN}"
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
