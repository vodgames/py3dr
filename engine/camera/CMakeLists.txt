add_library(py3d_camera
    Camera.cpp
    FlyCamera.cpp)

target_include_directories(py3d_camera PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")

target_link_libraries(py3d_camera PUBLIC py3d_math)
