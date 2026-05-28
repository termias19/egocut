cmake_minimum_required(VERSION 3.18)
project(egocut LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Public interface library. Implementation sources are released
# selectively; the headers in src/core/ document the contract.
add_library(egocut_core INTERFACE)
target_include_directories(egocut_core INTERFACE src/core)
