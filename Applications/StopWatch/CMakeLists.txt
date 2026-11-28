project(StopWatch LANGUAGES CXX)

include_directories(
    ../AppCommon
    ../../Utilities
)

add_executable(${PROJECT_NAME}
    stopwatchmain.cpp
    stopwatchapp.cpp
    stopwatchcore.cpp
    stopwatchloader.cpp
    stopwatchparser.cpp
    ../AppCommon/apputils.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE Utilities)
