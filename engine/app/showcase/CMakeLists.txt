add_library(py3d_app_showcase
    SceneAssets.cpp
    SceneCamera.cpp
    SceneLoop.cpp
    SceneShading.cpp
    SceneSource.cpp)

target_include_directories(py3d_app_showcase PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/../..")

target_compile_definitions(py3d_app_showcase
    PUBLIC
        PY3D_SCENE_MAX_LIGHT_COUNT=${py3d_scene_max_light_count})

target_link_libraries(py3d_app_showcase
    PUBLIC
        py3d_binding
        py3d_camera
        py3d_material
        py3d_memory_upload
        py3d_resource
        py3d_texture
        py3d_platform
        py3d_rendering
        py3d_rendering_shadow
        py3d_scene
        py3d_scene_file)
