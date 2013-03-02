project(CBKLibs) 
SET (CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/bin) 
SET (CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/lib)
SET (CMAKE_LIBRARY_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/lib)

include_directories($ENV{VISA_HOME}/INCLUDE CBKFlash)
link_directories($ENV{VISA_HOME}/lib/msc ${CMAKE_LIBRARY_OUTPUT_DIRECTORY})

add_subdirectory(Common_lib)
add_subdirectory(cbk_pkodll)
add_subdirectory(CBKFlash)
add_subdirectory(Conloader)

add_dependencies(CBKFlash cbk_pkodll)
add_dependencies(Conloader CBKFlash)

