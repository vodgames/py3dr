add_subdirectory(device)
add_subdirectory(presentation)

add_library(py3d_rhi
    CommandPool.cpp
    DebugMessenger.cpp
    VulkanInstance.cpp)

target_include_directories(py3d_rhi PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")

target_link_libraries(py3d_rhi
    PUBLIC
        py3d_rhi_device
        py3d_rhi_presentation)

target_compile_definitions(py3d_rhi
    PRIVATE
        $<$<CONFIG:Debug>:PY3D_ENABLE_VALIDATION_LAYERS>)
