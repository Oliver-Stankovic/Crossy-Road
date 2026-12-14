cmake_minimum_required (VERSION 3.15)
project(Projekt-R)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

file(COPY "assets/" DESTINATION "${CMAKE_BINARY_DIR}")

file(GLOB_RECURSE GameInteractive_Sources "${CMAKE_SOURCE_DIR}/src/model/*.cpp" "${CMAKE_SOURCE_DIR}/src/gui/GameInteractive.cpp")
add_executable(GameInteractive ${GameInteractive_Sources})
target_compile_features(GameInteractive PRIVATE cxx_std_17)
target_link_libraries(GameInteractive PRIVATE SFML::Graphics SFML::Window SFML::System)

file(GLOB_RECURSE GameNeuralNetwork_Sources "${CMAKE_SOURCE_DIR}/src/model/*.cpp" "${CMAKE_SOURCE_DIR}/src/gui/GameNeuralNetwork.cpp")
add_executable(GameNeuralNetwork ${GameNeuralNetwork_Sources})
target_compile_features(GameNeuralNetwork PRIVATE cxx_std_17)
target_link_libraries(GameNeuralNetwork PRIVATE SFML::Graphics SFML::Window SFML::System)

add_subdirectory(src/ganm)