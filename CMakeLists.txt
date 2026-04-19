cmake_minimum_required(VERSION 4.2)

project(Timesheet
    VERSION 1.0
    LANGUAGES C CXX)

# C++20
# Have to learn some features of C++20 standard eventually :)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add the subdirectories
add_subdirectory(app)
add_subdirectory(kernel)


# Since all files are in the same directory, no additional include directories needed