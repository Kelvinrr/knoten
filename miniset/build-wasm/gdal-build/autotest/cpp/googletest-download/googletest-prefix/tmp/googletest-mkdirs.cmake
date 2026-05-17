# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "/Users/krodriguez/repos/knoten/miniset/build-wasm/gdal-build/autotest/cpp/googletest-src")
  file(MAKE_DIRECTORY "/Users/krodriguez/repos/knoten/miniset/build-wasm/gdal-build/autotest/cpp/googletest-src")
endif()
file(MAKE_DIRECTORY
  "/Users/krodriguez/repos/knoten/miniset/build-wasm/gdal-build/autotest/cpp/googletest-build"
  "/Users/krodriguez/repos/knoten/miniset/build-wasm/gdal-build/autotest/cpp/googletest-download/googletest-prefix"
  "/Users/krodriguez/repos/knoten/miniset/build-wasm/gdal-build/autotest/cpp/googletest-download/googletest-prefix/tmp"
  "/Users/krodriguez/repos/knoten/miniset/build-wasm/gdal-build/autotest/cpp/googletest-download/googletest-prefix/src/googletest-stamp"
  "/Users/krodriguez/repos/knoten/miniset/build-wasm/gdal-build/autotest/cpp/googletest-download/googletest-prefix/src"
  "/Users/krodriguez/repos/knoten/miniset/build-wasm/gdal-build/autotest/cpp/googletest-download/googletest-prefix/src/googletest-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/Users/krodriguez/repos/knoten/miniset/build-wasm/gdal-build/autotest/cpp/googletest-download/googletest-prefix/src/googletest-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/Users/krodriguez/repos/knoten/miniset/build-wasm/gdal-build/autotest/cpp/googletest-download/googletest-prefix/src/googletest-stamp${cfgdir}") # cfgdir has leading slash
endif()
