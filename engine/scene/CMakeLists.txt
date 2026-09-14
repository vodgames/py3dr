add_library(py3d_scene
    LightingDescription.cpp
    Scene.cpp
    Transform.cpp)

target_include_directories(py3d_scene PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")

target_link_libraries(py3d_scene PUBLIC py3d_math)

add_subdirectory(file)
