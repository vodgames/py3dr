add_library(py3d_rhi_device
    PhysicalDeviceInfo.cpp
    PhysicalDeviceSelector.cpp
    QueueFamilies.cpp
    RenderDevice.cpp)

target_include_directories(py3d_rhi_device PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/../..")

target_link_libraries(py3d_rhi_device PUBLIC Vulkan::Vulkan)
