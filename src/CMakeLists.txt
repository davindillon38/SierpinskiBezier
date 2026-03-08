#New Module CMake Template written by Scott Nykl. This requires the engine is already built.
cmake_minimum_required(VERSION 3.20.0 FATAL_ERROR)
PROJECT( "BezierSierpinski" )
set_property( DIRECTORY PROPERTY VS_STARTUP_PROJECT "${PROJECT_NAME}" )
set_property( GLOBAL PROPERTY USE_FOLDERS ON )

FILE( GLOB sources ${CMAKE_SOURCE_DIR}/*.cpp )
FILE( GLOB headers ${CMAKE_SOURCE_DIR}/*.h )
message( STATUS "HEADERS: ${headers}" )
message( STATUS "SOURCES: ${sources}" )

SET( aftrModuleCMakeHelperCmakeIncludePath "../../../include/cmake/aftrModuleCMakeHelper.cmake" )
include( ${aftrModuleCMakeHelperCmakeIncludePath} )

SET( aftrModuleCommonProjectIncludesAndLibs "${AFTR_PATH_TO_CMAKE_SCRIPTS}/aftrModuleCommonProjectIncludesAndLibs.cmake" )
include( ${aftrModuleCommonProjectIncludesAndLibs} )

print_aftr_cmake_vars()

MESSAGE( STATUS "CMAKE_CXX_FLAGS: ${CMAKE_CXX_FLAGS}" )
MESSAGE( STATUS "CMAKE_C_FLAGS  : ${CMAKE_C_FLAGS}" )

if( "${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU" OR
    "${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang" )
elseif( "${CMAKE_CXX_COMPILER_ID}" STREQUAL "MSVC" )
endif()

IF( WIN32 )
   TARGET_LINK_LIBRARIES( ${PROJECT_NAME} PRIVATE )
ENDIF()

IF( UNIX )
   TARGET_LINK_LIBRARIES( ${PROJECT_NAME} PRIVATE )
ENDIF()

TARGET_INCLUDE_DIRECTORIES( ${PROJECT_NAME} PRIVATE )

SET( CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${warnings} ${cppFlags}" )
SET( CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${warnings}" )
MESSAGE( STATUS "CMAKE_CXX_FLAGS: ${CMAKE_CXX_FLAGS}" )
MESSAGE( STATUS "CMAKE_C_FLAGS  : ${CMAKE_C_FLAGS}" )
