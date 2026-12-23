cmake_minimum_required(VERSION 3.10)
project(dynfetch VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_EXTENSIONS ON)

add_executable(dynfetch
    src/main.c
    src/util.c
    src/color.c
    src/options.c
    src/logo.c
    src/info.c
    src/display.c
)

target_compile_options(dynfetch PRIVATE -Wall -Wextra)
target_link_libraries(dynfetch PRIVATE m)

include(GNUInstallDirs)
install(TARGETS dynfetch RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY animations/
        DESTINATION ${CMAKE_INSTALL_DATADIR}/dynfetch/animations
        FILES_MATCHING PATTERN "*.anim")
install(DIRECTORY presets/
        DESTINATION ${CMAKE_INSTALL_DATADIR}/dynfetch/presets
        FILES_MATCHING PATTERN "*.conf")
