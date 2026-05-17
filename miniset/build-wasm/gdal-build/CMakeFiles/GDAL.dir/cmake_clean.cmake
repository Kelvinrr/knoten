file(REMOVE_RECURSE
  "libgdal.a"
  "libgdal.pdb"
)

# Per-language clean rules from dependency scanning.
foreach(lang C CXX)
  include(CMakeFiles/GDAL.dir/cmake_clean_${lang}.cmake OPTIONAL)
endforeach()
