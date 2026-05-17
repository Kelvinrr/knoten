# Install script for directory: /Users/krodriguez/repos/knoten/miniset/external/PROJ/include/proj

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "TRUE")
endif()

# Set path to fallback-tool for dependency-resolution.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/Users/krodriguez/miniforge3/envs/miniset/bin/llvm-objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/proj" TYPE FILE FILES
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/include/proj/util.hpp"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/include/proj/metadata.hpp"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/include/proj/common.hpp"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/include/proj/coordinates.hpp"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/include/proj/crs.hpp"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/include/proj/datum.hpp"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/include/proj/coordinatesystem.hpp"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/include/proj/coordinateoperation.hpp"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/include/proj/io.hpp"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/include/proj/nn.hpp"
    )
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/Users/krodriguez/repos/knoten/miniset/build-wasm/proj-build/include/proj/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
