add_library(py3d_pipeline
    GraphicsPipeline.cpp
    PipelineStates.cpp
    ShaderBinary.cpp
    ShaderModule.cpp)

target_include_directories(py3d_pipeline PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")

target_link_libraries(py3d_pipeline PUBLIC Vulkan::Vulkan)
