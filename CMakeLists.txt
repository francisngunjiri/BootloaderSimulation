cmake_minimum_required(VERSION 3.16)

project(BootloaderSim LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTKMM gtkmm-4.0)

find_package(VTK COMPONENTS 
    CommonCore 
    RenderingContextOpenGL2 
    InteractionStyle
)

add_library(boot_engine STATIC boot_engine.c)

add_executable(${PROJECT_NAME} main.cpp)

if(GTKMM_FOUND)
    target_link_libraries(${PROJECT_NAME}
        PRIVATE
        boot_engine
        ${GTKMM_LDFLAGS}
    )
    
    target_include_directories(${PROJECT_NAME}
        PRIVATE
        ${GTKMM_INCLUDE_DIRS}
        .
    )
    
    target_compile_options(${PROJECT_NAME} PRIVATE ${GTKMM_CFLAGS_OTHER})
endif()

if(VTK_FOUND)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${VTK_LIBRARIES})
    target_include_directories(${PROJECT_NAME} PRIVATE ${VTK_INCLUDE_DIRS})
endif()