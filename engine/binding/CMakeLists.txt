add_library(py3d_binding
    DescriptorPool.cpp
    DescriptorPoolSizes.cpp
    DescriptorSetLayout.cpp
    DescriptorWrites.cpp
    UniformBufferSet.cpp)

target_include_directories(py3d_binding PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")

target_link_libraries(py3d_binding
    PUBLIC
        py3d_memory
        Vulkan::Vulkan)
