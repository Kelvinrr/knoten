# BuildWasmDependencies.cmake
# Use ExternalProject to build PROJ and GDAL at build-time (not configure-time)

if(NOT EMSCRIPTEN)
    return()
endif()

message(STATUS "Configuring WebAssembly dependencies as external projects...")

include(ExternalProject)

set(WASM_DEPS_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external")
set(WASM_DEPS_INSTALL_DIR "${CMAKE_CURRENT_BINARY_DIR}/wasm-deps")

# ==============================================================================
# PROJ External Project
# ==============================================================================

set(PROJ_INSTALL_DIR "${WASM_DEPS_INSTALL_DIR}/proj")

ExternalProject_Add(proj_external
    SOURCE_DIR "${WASM_DEPS_SOURCE_DIR}/proj"
    BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/proj-build"
    BUILD_COMMAND ${CMAKE_MAKE_PROGRAM} -j4
    CMAKE_ARGS
        -DCMAKE_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}
        -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
        -DCMAKE_BUILD_TYPE=Release
        -DCMAKE_INSTALL_PREFIX=${PROJ_INSTALL_DIR}
        -DBUILD_SHARED_LIBS=OFF
        -DENABLE_TIFF=OFF
        -DENABLE_CURL=OFF
        -DBUILD_TESTING=OFF
        -DBUILD_PROJSYNC=OFF
        -DBUILD_APPS=OFF  # Don't build CLI apps
        -DBUILD_CCT=OFF
        -DBUILD_CS2CS=OFF
        -DBUILD_GEOD=OFF
        -DBUILD_GIE=OFF
        -DBUILD_PROJ=OFF
        -DBUILD_PROJINFO=OFF
    BUILD_BYPRODUCTS
        ${PROJ_INSTALL_DIR}/lib/libproj.a
        ${PROJ_INSTALL_DIR}/include/proj.h
        ${PROJ_INSTALL_DIR}/share/proj/proj.db
        ${PROJ_INSTALL_DIR}/share/proj/proj.ini
    INSTALL_DIR ${PROJ_INSTALL_DIR}
)

# ==============================================================================
# GDAL External Project (depends on PROJ)
# ==============================================================================

set(GDAL_INSTALL_DIR "${WASM_DEPS_INSTALL_DIR}/gdal")

# Create a CURL configuration file that GDAL can use
# Get the actual Emscripten sysroot include path
get_filename_component(EMSCRIPTEN_SYSROOT "${CMAKE_C_COMPILER}" DIRECTORY)
get_filename_component(EMSCRIPTEN_SYSROOT "${EMSCRIPTEN_SYSROOT}/../lib/emscripten-3.1.58/cache/sysroot/include" ABSOLUTE)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/CURLConfig.cmake" "
if(NOT TARGET CURL::libcurl)
    add_library(CURL::libcurl INTERFACE IMPORTED)
    set_target_properties(CURL::libcurl PROPERTIES
        INTERFACE_LINK_LIBRARIES \"-lfetch\"
    )
endif()
set(CURL_FOUND TRUE)
set(CURL_LIBRARIES \"-lfetch\")
set(CURL_VERSION_STRING \"8.0.0\")
")

ExternalProject_Add(gdal_external
    DEPENDS proj_external
    SOURCE_DIR "${WASM_DEPS_SOURCE_DIR}/gdal"
    BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/gdal-build"
    BUILD_COMMAND ${CMAKE_MAKE_PROGRAM} -j4
    CMAKE_ARGS
        -DCMAKE_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}
        -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
        -DCMAKE_BUILD_TYPE=Release
        -DCMAKE_INSTALL_PREFIX=${GDAL_INSTALL_DIR}
        -DBUILD_SHARED_LIBS=OFF
        -DGDAL_BUILD_OPTIONAL_DRIVERS=OFF
        -DOGR_BUILD_OPTIONAL_DRIVERS=OFF
        -DGDAL_USE_GEOTIFF_INTERNAL=ON
        -DGDAL_USE_TIFF_INTERNAL=ON
        -DGDAL_USE_ZLIB=ON
        -DGDAL_USE_JPEG_INTERNAL=ON
        -DGDAL_USE_PNG=OFF
        -DGDAL_USE_PROJ=ON
        -DPROJ_INCLUDE_DIR=${PROJ_INSTALL_DIR}/include
        -DPROJ_LIBRARY=${PROJ_INSTALL_DIR}/lib/libproj.a
        -DGDAL_USE_CURL=ON
        -DCURL_DIR=${CMAKE_CURRENT_BINARY_DIR}
        -DCMAKE_PREFIX_PATH=${CMAKE_CURRENT_BINARY_DIR}
        -DGDAL_ENABLE_DRIVER_HTTP=ON
        -DGDAL_USE_HDF4=OFF
        -DGDAL_USE_HDF5=OFF
        -DGDAL_USE_NETCDF=OFF
        -DGDAL_USE_GEOS=OFF
        -DGDAL_USE_SQLITE3=OFF
        -DGDAL_USE_POSTGRESQL=OFF
        -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY
        -DHAVE_FOPEN64=0
        -DHAVE_FSEEK64=0
        -DHAVE_FTELL64=0
        -DHAVE_STAT64=0
        -DBUILD_APPS=OFF  # Don't build CLI apps
        -DBUILD_TESTING=OFF  # Don't build tests
    BUILD_BYPRODUCTS
        ${GDAL_INSTALL_DIR}/lib/libgdal.a
        ${GDAL_INSTALL_DIR}/include/gdal.h
    INSTALL_DIR ${GDAL_INSTALL_DIR}
)

# Set variables in current scope (will be visible to parent)
set(PROJ_INCLUDE_DIR "${PROJ_INSTALL_DIR}/include")
set(PROJ_LIBRARY "${PROJ_INSTALL_DIR}/lib/libproj.a")
set(PROJ_FOUND TRUE)

set(GDAL_INCLUDE_DIR "${GDAL_INSTALL_DIR}/include")
set(GDAL_LIBRARY "${GDAL_INSTALL_DIR}/lib/libgdal.a")
set(GDAL_FOUND TRUE)

message(STATUS "External projects configured:")
message(STATUS "  - PROJ will be built to: ${PROJ_INSTALL_DIR}")
message(STATUS "  - GDAL will be built to: ${GDAL_INSTALL_DIR}")
message(STATUS "  - Dependencies will be built when you run 'make miniset_wasm'")
