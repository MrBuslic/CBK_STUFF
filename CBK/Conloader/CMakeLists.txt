project(Conloader)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

SET(HEADERS RomAPI.h targetver.h stdafx.h)
SET(SOURCES Conloader.cpp stdafx.cpp)

set (Boost_USE_STATIC_LIBS ON)
set (Boost_USE_MULTITHREADED ON)
set (Boost_USE_STATIC_RUNTIME    OFF)

find_package (Boost 1.47.0 REQUIRED)
include_directories(${Boost_INCLUDE_DIRS})

link_directories(${Boost_LIBRARIES} ${Boost_LIBRARY_DIRS})

add_executable(Conloader ${HEADERS} ${SOURCES})
target_link_libraries (Conloader cbk_pkodll.lib CBKFlash.lib ${Boost_LIBRARIES})