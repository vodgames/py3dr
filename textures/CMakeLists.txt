set(texture_sources
    Grid.png
    Surface.png)
set(texture_files "")

foreach(texture_source IN LISTS texture_sources)
    list(APPEND texture_files "${CMAKE_CURRENT_SOURCE_DIR}/${texture_source}")
endforeach()

add_custom_target(py3d_textures SOURCES ${texture_files})

set_property(TARGET py3d_textures PROPERTY TEXTURE_FILES "${texture_files}")
