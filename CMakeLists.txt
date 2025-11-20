cmake_minimum_required(VERSION 3.10)
project(monitor CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIRS})
# Workaround for missing C++ headers in default search path
include_directories(SYSTEM /Library/Developer/CommandLineTools/SDKs/MacOSX.sdk/usr/include/c++/v1)

include_directories(include)
file(GLOB SOURCES "src/*.cpp")
# Exclude main.cpp and logger.cpp from the common sources if they are in src/
list(REMOVE_ITEM SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")
list(REMOVE_ITEM SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/logger.cpp") # In case it exists later

add_executable(monitor src/main.cpp ${SOURCES})
target_link_libraries(monitor ${CURSES_LIBRARIES})
set_property(TARGET monitor PROPERTY CXX_STANDARD 17)
target_compile_options(monitor PRIVATE -Wall -Wextra)

add_executable(logger src/logger.cpp)
set_property(TARGET logger PROPERTY CXX_STANDARD 17)
target_compile_options(logger PRIVATE -Wall -Wextra)
