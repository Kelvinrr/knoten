#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "miniset::miniset" for configuration "Release"
set_property(TARGET miniset::miniset APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(miniset::miniset PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libminiset.a"
  )

list(APPEND _cmake_import_check_targets miniset::miniset )
list(APPEND _cmake_import_check_files_for_miniset::miniset "${_IMPORT_PREFIX}/lib/libminiset.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
