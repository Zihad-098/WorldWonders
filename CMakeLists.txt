# Alternative to the .sln: in Visual Studio use File > Open > Folder... on this directory.
cmake_minimum_required(VERSION 3.15)
project(WorldWonders CXX)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)       # with vcpkg: find_package(GLUT) resolves freeglut

add_executable(WorldWonders
    main.cpp SceneManager.cpp Input.cpp Common.cpp
    Airport.cpp China.cpp India.cpp Jordan.cpp Italy.cpp Peru.cpp)
target_link_libraries(WorldWonders PRIVATE OpenGL::GL OpenGL::GLU GLUT::GLUT)
if(MSVC)
    target_compile_definitions(WorldWonders PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
