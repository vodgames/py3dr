add_library(py3d_rendering_shadow
    LightView.cpp
    ShadowMap.cpp
    ShadowPass.cpp)

target_include_directories(py3d_rendering_shadow PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/../..")

target_link_libraries(py3d_rendering_shadow
    PUBLIC
        py3d_camera
        py3d_rendering
        py3d_rendering_attachment
        py3d_rendering_drawing
        py3d_texture)
