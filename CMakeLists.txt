cmake_minimum_required(VERSION 3.16)

project(SimulSpatiale LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SimulSpatiale main.cpp
    window.cpp
    ReadConf.cpp
    corps.cpp
    include/window.h include/vecteur.h include/json.hpp include/corps.h include/ReadConf.h include/rlgl.h include/raymath.h include/raylib.h
    solveur.h
    include/etat.h
    moteur.h moteur.cpp)

include(GNUInstallDirs)

# link_directories("C:/Users/PC/Programmation/C-C++/Github/SimulSpatiale/lib")
target_link_libraries(SimulSpatiale PRIVATE raylib)
install(TARGETS SimulSpatiale
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
