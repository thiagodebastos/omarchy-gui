cmake_minimum_required(VERSION 4.2.0)
project(OmarchyGUI
  LANGUAGES CXX
  VERSION 0.0.1)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_program(CCACHE_FOUND ccache)
if(CCACHE_FOUND)
  set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE ccache)
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTKMM REQUIRED gtkmm-4.0)

# Fetch nlohmann/json
include(FetchContent)
FetchContent_Declare(
  json
  URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
)
FetchContent_MakeAvailable(json)

add_executable(OmarchyGUI
  src/main.cpp
  src/ConfigWindow.cpp
  src/pages/MonitorsPage.cpp
)
target_link_libraries(OmarchyGUI
  ${GTKMM_LIBRARIES}
  nlohmann_json::nlohmann_json
)
target_include_directories(OmarchyGUI PRIVATE ${GTKMM_INCLUDE_DIRS})
target_compile_options(OmarchyGUI PRIVATE ${GTKMM_CFLAGS_OTHER})

# Set output directory
set_target_properties(OmarchyGUI  PROPERTIES RUNTIME_OUTPUT_DIRECTORY
                                              ${CMAKE_BINARY_DIR}/bin)
