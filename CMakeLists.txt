cmake_minimum_required(VERSION 3.24)
project(wheel_link LANGUAGES C CXX)

# Path to your SHVI SDK checkout: the same one you built shvi_core.dll from.
set(SHVI_SDK "$ENV{SHVI_SDK}" CACHE PATH "Path to an SHVI SDK checkout")
if(NOT EXISTS "${SHVI_SDK}/sdk/cmake/ShviMod.cmake")
  message(FATAL_ERROR "Set SHVI_SDK to your SHVI SDK checkout, e.g. -DSHVI_SDK=D:/src/shvi-sdk")
endif()
include("${SHVI_SDK}/sdk/cmake/ShviMod.cmake")

enable_testing()
# win64 -> build/shvi/plugins/wheel_link.asi ; also adds a wheel_link_sim test
shvi_add_mod(wheel_link SOURCES src/main.cpp)
