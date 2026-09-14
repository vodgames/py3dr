add_library(py3d_rendering_drawing MeshDrawRecorder.cpp)

target_include_directories(py3d_rendering_drawing PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/../..")

target_link_libraries(py3d_rendering_drawing PUBLIC py3d_scene Vulkan::Vulkan)
