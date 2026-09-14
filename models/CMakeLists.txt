set(model_sources
    Cube.obj
    Ground.obj
    Pyramid.obj)
set(model_files "")

foreach(model_source IN LISTS model_sources)
    list(APPEND model_files "${CMAKE_CURRENT_SOURCE_DIR}/${model_source}")
endforeach()

add_custom_target(py3d_models SOURCES ${model_files})

set_property(TARGET py3d_models PROPERTY MODEL_FILES "${model_files}")
