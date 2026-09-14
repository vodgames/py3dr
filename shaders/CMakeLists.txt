set(shader_sources Depth.vert Mesh.vert Mesh.frag)
set(compiled_shaders "")

foreach(shader_source IN LISTS shader_sources)
    set(compiled_shader "${CMAKE_CURRENT_BINARY_DIR}/${shader_source}.spv")
    add_custom_command(
        OUTPUT "${compiled_shader}"
        COMMAND Vulkan::glslc "-DPY3D_SCENE_MAX_LIGHT_COUNT=${py3d_scene_max_light_count}"
                "${CMAKE_CURRENT_SOURCE_DIR}/${shader_source}" -o "${compiled_shader}"
        DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${shader_source}"
        COMMENT "Compiling ${shader_source}"
        VERBATIM)
    list(APPEND compiled_shaders "${compiled_shader}")
endforeach()

add_custom_target(py3d_shaders ALL DEPENDS ${compiled_shaders})

set_property(TARGET py3d_shaders PROPERTY SHADER_BINARIES "${compiled_shaders}")
