add_subdirectory(drawing)
add_subdirectory(attachment)

add_library(py3d_rendering
    FramePresentationPolicy.cpp
    FrameRenderer.cpp
    FrameSynchronization.cpp)

target_include_directories(py3d_rendering PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")

target_link_libraries(py3d_rendering
    PUBLIC
        py3d_memory
        py3d_rendering_attachment
        py3d_rendering_drawing
        py3d_rhi)

add_subdirectory(shadow)
