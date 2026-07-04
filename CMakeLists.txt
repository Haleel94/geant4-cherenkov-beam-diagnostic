cmake_minimum_required(VERSION 3.10 FATAL_ERROR)
project(MyGeant4Project)

# Find Geant4 with UI and visualization modules
find_package(Geant4 REQUIRED ui_all vis_all)

# Include Geant4 headers and macros
include(${Geant4_USE_FILE})

# Include project headers
include_directories(${PROJECT_SOURCE_DIR})

# Define executable and source files
add_executable(myApp
    main.cc
    construction.cc
    physics.cc
    action.cc
    generator.cc
    run.cc
    detector.cc
    event.cc
    stepping.cc
    
)

# Link Geant4 libraries
target_link_libraries(myApp PRIVATE ${Geant4_LIBRARIES})

# Optional: if Geant4 is built with multi-threading
if(Geant4_ENABLE_MULTITHREADED)
    target_compile_definitions(myApp PRIVATE GEANT4_USE_MT)
endif()

