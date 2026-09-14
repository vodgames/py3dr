find_package(Stb REQUIRED)

add_library(py3d_texture
    ImageFile.cpp
    Sampler.cpp
    Texture.cpp)

target_include_directories(py3d_texture
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/.."
    PRIVATE "${Stb_INCLUDE_DIR}")

target_link_libraries(py3d_texture
    PUBLIC
        py3d_memory
        Vulkan::Vulkan)
