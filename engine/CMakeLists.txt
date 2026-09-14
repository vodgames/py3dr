add_subdirectory(math)
add_subdirectory(rhi)
add_subdirectory(pipeline)
add_subdirectory(geometry)
add_subdirectory(memory)
add_subdirectory(binding)
add_subdirectory(texture)
add_subdirectory(material)
add_subdirectory(camera)
add_subdirectory(scene)
add_subdirectory(resource)
add_subdirectory(rendering)
add_subdirectory(platform)
add_subdirectory(app)

add_executable(py3d Main.cpp)

target_link_libraries(py3d PRIVATE py3d_app)

set(runtime_output_directory "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>")

set_target_properties(py3d PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${runtime_output_directory}"
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")

function(py3d_deploy_resources subdirectory source_files output_variable)
    set(deployed_files "")
    foreach(source_file IN LISTS source_files)
        get_filename_component(resource_name "${source_file}" NAME)
        set(deployed_file "${runtime_output_directory}/${subdirectory}/${resource_name}")
        add_custom_command(
            OUTPUT "${deployed_file}"
            COMMAND "${CMAKE_COMMAND}" -E make_directory "${runtime_output_directory}/${subdirectory}"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${source_file}" "${deployed_file}"
            DEPENDS "${source_file}"
            COMMENT "Deploying ${resource_name}"
            VERBATIM)
        list(APPEND deployed_files "${deployed_file}")
    endforeach()
    set(${output_variable} "${deployed_files}" PARENT_SCOPE)
endfunction()

get_target_property(compiled_shaders py3d_shaders SHADER_BINARIES)
get_target_property(model_files py3d_models MODEL_FILES)
get_target_property(texture_files py3d_textures TEXTURE_FILES)
get_target_property(scene_files py3d_scenes SCENE_FILES)

py3d_deploy_resources(shaders "${compiled_shaders}" deployed_shaders)
py3d_deploy_resources(models "${model_files}" deployed_models)
py3d_deploy_resources(textures "${texture_files}" deployed_textures)
py3d_deploy_resources(scenes "${scene_files}" deployed_scenes)

add_custom_target(py3d_resources ALL
    DEPENDS ${deployed_shaders} ${deployed_models} ${deployed_textures} ${deployed_scenes})

add_dependencies(py3d py3d_resources)
