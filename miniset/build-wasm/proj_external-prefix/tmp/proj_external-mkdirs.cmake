# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "/Users/krodriguez/repos/knoten/miniset/external/proj")
  file(MAKE_DIRECTORY "/Users/krodriguez/repos/knoten/miniset/external/proj")
endif()
file(MAKE_DIRECTORY
  "/Users/krodriguez/repos/knoten/miniset/build-wasm/proj-build"
  "/Users/krodriguez/repos/knoten/miniset/build-wasm/wasm-deps/proj"
  "/Users/krodriguez/repos/knoten/miniset/build-wasm/proj_external-prefix/tmp"
  "/Users/krodriguez/repos/knoten/miniset/build-wasm/proj_external-prefix/src/proj_external-stamp"
  "/Users/krodriguez/repos/knoten/miniset/build-wasm/proj_external-prefix/src"
  "/Users/krodriguez/repos/knoten/miniset/build-wasm/proj_external-prefix/src/proj_external-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/Users/krodriguez/repos/knoten/miniset/build-wasm/proj_external-prefix/src/proj_external-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/Users/krodriguez/repos/knoten/miniset/build-wasm/proj_external-prefix/src/proj_external-stamp${cfgdir}") # cfgdir has leading slash
endif()
