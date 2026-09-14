add_library(py3d_math
    Bounds.cpp
    Matrix4.cpp
    Vector3.cpp)

target_include_directories(py3d_math PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")
