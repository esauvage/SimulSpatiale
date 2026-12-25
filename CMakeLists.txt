cmake_minimum_required(VERSION 3.16)

project(SimulSpatiale LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SimulSpatiale main.cpp
    window.h window.cpp
    ReadConf.cpp main.cpp corps.h corps.cpp conf.sconf ReadConf.h)

include(GNUInstallDirs)

# link_directories("C:/Users/PC/Programmation/C-C++/Github/SimulSpatiale/lib")
target_link_libraries(SimulSpatiale raylib)
install(TARGETS SimulSpatiale
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
