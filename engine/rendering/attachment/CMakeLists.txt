add_library(py3d_rendering_attachment
    ColorImage.cpp
    DepthImage.cpp
    Multisampling.cpp
    RenderTarget.cpp)

target_include_directories(py3d_rendering_attachment PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/../..")

target_link_libraries(py3d_rendering_attachment
    PUBLIC
        py3d_memory
        py3d_rendering_drawing)
