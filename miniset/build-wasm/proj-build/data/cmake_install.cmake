# Install script for directory: /Users/krodriguez/repos/knoten/miniset/external/PROJ/data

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
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/proj.ini;/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/world;/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/other.extra;/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/nad27;/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/GL27;/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/nad83;/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/nad.lst;/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/CH;/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/ITRF2000;/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/ITRF2008;/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/ITRF2014;/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/proj.db;/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/deformation_model.schema.json;/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/projjson.schema.json;/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj/triangulation.schema.json")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  file(INSTALL DESTINATION "/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj/share/proj" TYPE FILE FILES
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/data/proj.ini"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/data/world"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/data/other.extra"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/data/nad27"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/data/GL27"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/data/nad83"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/data/nad.lst"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/data/CH"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/data/ITRF2000"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/data/ITRF2008"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/data/ITRF2014"
    "/Users/krodriguez/repos/knoten/miniset/build-wasm/proj-build/data/proj.db"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/data/deformation_model.schema.json"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/data/projjson.schema.json"
    "/Users/krodriguez/repos/knoten/miniset/external/PROJ/data/triangulation.schema.json"
    )
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/Users/krodriguez/repos/knoten/miniset/build-wasm/proj-build/data/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
