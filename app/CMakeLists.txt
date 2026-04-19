# Set the sources for the user-space app 'timesheet'
set(APP_SOURCES
    main.cpp
    Session.cpp
    Timer.cpp
)

# Include platform specific sources
if(WIN32)
    list(APPEND APP_SOURCES
        windows/Keys.cpp
    )
elseif(UNIX)
    list(APPEND APP_SOURCES
        linux/Keys.cpp
    )
endif()

# Compile all our sources into the timesheet executable
add_executable(timesheet ${APP_SOURCES})

# Add the current directory to the includes
# allows files under linux/ or windows/ to see
# things like PAL.hpp
target_include_directories(timesheet PRIVATE .)
