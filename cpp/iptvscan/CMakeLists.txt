cmake_minimum_required(VERSION 3.15)
project(MyIPTVProject CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt.git
  GIT_TAG	 1be298e1bd68957e4cd352e1f676f00e07dcfb57
) # 12.2.0
FetchContent_MakeAvailable(fmt)

FetchContent_Declare(
  cpr
  GIT_REPOSITORY https://github.com/libcpr/cpr.git
  GIT_TAG        3139b2682f0b1d6af8c7ae48cf400f9d9988deec
) # 1.15.1
FetchContent_MakeAvailable(cpr)

find_package(Boost REQUIRED)

FetchContent_Declare(json
    GIT_REPOSITORY https://github.com/nlohmann/json
    GIT_TAG v3.12.0
)
FetchContent_MakeAvailable(json)

add_executable(iptvscan iptvscan.cpp)

target_link_libraries(
iptvscan PRIVATE
fmt::fmt
cpr::cpr
nlohmann_json::nlohmann_json
)
