project(RomCalc)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

SET(HEADERS ../CBKFlash/Rom.h)
SET(SOURCES RomCalc.cpp ../)

add_executable(RomCalc ${HEADERS} ${SOURCES})
target_link_libraries (RomCalc cbk_pkodll.lib CBKFlash.lib)

add_definitions(-D_AFXDLL)

add_dependencies(RomCalc CBKFlash cbk_pkodll Common_lib)