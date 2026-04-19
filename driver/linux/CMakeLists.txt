set(DRIVER ${CMAKE_PROJECT_NAME}.ko)
set(DRIVER_SOURCES
    keys.c
)

# Following taken from https://github.com/enginning/cmake-kernel-module

# Add the kernel module definitions
add_definitions(
    -D__KERNEL__
    -DMODULE
)

# Find the kernel release
execute_process(
    COMMAND uname -r
    OUTPUT_VARIABLE KERNEL_RELEASE
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

# Find the headers
find_path(
        KERNELHEADERS_DIR
        include/linux/user.h
        PATHS /usr/src/linux-headers-${KERNEL_RELEASE}
)

message(STATUS "Kernel release: ${KERNEL_RELEASE}")
message(STATUS "Kernel headers: ${KERNELHEADERS_DIR}")

# Add header files
include_directories(
        ${KERNELHEADERS_DIR}/include
)

# Construct the make command
set(KBUILD_CMD $(MAKE) -C ${KERNELHEADERS_DIR} modules M=${CMAKE_CURRENT_BINARY_DIR} src=${CMAKE_CURRENT_SOURCE_DIR})

# Process our sources to put into a Kbuild file
set(DRIVER_OBJ_LIST "")
foreach(SRC ${DRIVER_SOURCES})
    string(REPLACE ".c" ".o" OBJ ${SRC})
    list(APPEND DRIVER_OBJ_LIST ${OBJ})
endforeach()

# Construct the Kbuild file
FILE(
    WRITE ${CMAKE_CURRENT_SOURCE_DIR}/Kbuild
    "obj-m := ${DRIVER_OBJ_LIST}"
)

# Create the command to build our driver
add_custom_command(
    OUTPUT ${DRIVER}
    COMMAND ${KBUILD_CMD}
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    DEPENDS ${DRIVER_SOURCES} VERBATIM
)

# And add it to a target
add_custom_target(driver ALL DEPENDS ${DRIVER})