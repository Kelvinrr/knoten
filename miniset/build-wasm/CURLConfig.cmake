
if(NOT TARGET CURL::libcurl)
    add_library(CURL::libcurl INTERFACE IMPORTED)
    set_target_properties(CURL::libcurl PROPERTIES
        INTERFACE_LINK_LIBRARIES "-lfetch"
    )
endif()
set(CURL_FOUND TRUE)
set(CURL_LIBRARIES "-lfetch")
set(CURL_VERSION_STRING "8.0.0")
