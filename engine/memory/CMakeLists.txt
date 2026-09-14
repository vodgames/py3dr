add_library(py3d_memory
    Buffer.cpp
    DeviceMemory.cpp
    Image.cpp
    MemoryTypeSelector.cpp)

target_include_directories(py3d_memory PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")

target_link_libraries(py3d_memory PUBLIC Vulkan::Vulkan)

add_subdirectory(upload)
