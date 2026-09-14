set(scene_sources Default.json)
set(scene_files "")

foreach(scene_source IN LISTS scene_sources)
    list(APPEND scene_files "${CMAKE_CURRENT_SOURCE_DIR}/${scene_source}")
endforeach()

add_custom_target(py3d_scenes SOURCES ${scene_files})

set_property(TARGET py3d_scenes PROPERTY SCENE_FILES "${scene_files}")
