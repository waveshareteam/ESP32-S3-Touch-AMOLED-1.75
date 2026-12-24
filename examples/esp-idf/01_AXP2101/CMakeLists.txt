# The following five lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.5)

# The board defaults describe the display applications. Apply this PMU-only
# project's original flash, memory and CPU settings after board selection.
set(board_defaults "components/gen_bmgr_codes/board_manager.defaults")
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/${board_defaults}")
    set(SDKCONFIG_DEFAULTS "${board_defaults};sdkconfig.defaults")
endif()

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(XPowersLib_Example)
