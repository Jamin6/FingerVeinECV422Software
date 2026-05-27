cmake_minimum_required (VERSION 2.8)

project(ecfv_sdk)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_BUILD_TYPE Release)
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS} -std=c++11 -fPIC -pthread -Wall")
set(CMAKE_CXX_FLAGS_DEBUG   "${CMAKE_CXX_FLAGS} -std=c++11 -fPIC -pthread -Wall -g")

set(cur_path ${CMAKE_CURRENT_LIST_DIR})
set(LIBRARY_OUTPUT_PATH ${cur_path}/../bin/linux)
set(EXECUTABLE_OUTPUT_PATH ${cur_path}/../bin/linux)

# get plat type
set(plat "x86")
EXECUTE_PROCESS(COMMAND arch TIMEOUT 5 OUTPUT_VARIABLE ARCH_TYPE OUTPUT_STRIP_TRAILING_WHITESPACE )
if(ARCH_TYPE MATCHES ".*arm*")
    set(plat "arm")
elseif(ARCH_TYPE MATCHES ".*x86*")
    set(plat "x86")
elseif(ARCH_TYPE MATCHES ".*mips*")
    set(plat "mips")
elseif(ARCH_TYPE MATCHES ".*loongarch64*")
    set(plat "loong")
endif()

#find_path(LIBUDEV_INCLUDE_DIR libudev.h)
#find_library(LIBUDEV_LIBRARY NAMES udev PATHS /usr/lib)

include_directories(${cur_path}/../include)
include_directories(${cur_path}/../extern)
#include_directories(${cur_path}/../extern/imgopt)
#include_directories(${cur_path}/../extern/base64)
#include_directories(${cur_path}/../extern/jsoncpp)
include_directories(${cur_path}/../extern/multfunc)
include_directories(${cur_path}/../extern/getchar_cls)

#aux_source_directory(${cur_path}/../extern/imgopt imghdl_LIST)
#aux_source_directory(${cur_path}/../extern/base64 base64_LIST)
#aux_source_directory(${cur_path}/../extern/jsoncpp jsoncpp_LIST)
aux_source_directory(${cur_path}/../extern/multfunc multfunc_LIST)
aux_source_directory(${cur_path}/../extern/getchar_cls getchar_LIST)
#aux_source_directory(${cur_path}/ SRC_LIST)
set(SRC_LIST sdk_test.cpp)

#set(libjpeg ${cur_path}/../extern/libs/libjpeg_${plat}.a)
#set(tesopic ${cur_path}/../extern/libs/TesoPics64_${plat}.a)
#set(ecfv_dev_lib ${cur_path}/../extern/libs/libecfv_dev_${plat}.a)

set(targetapp sdk_test)
add_executable(${targetapp} 
    ${multfunc_LIST}
    ${getchar_LIST}
    ${SRC_LIST}
)
target_link_libraries(${targetapp} dl)
