add_subdirectory(showcase)

add_library(py3d_app
    Application.cpp
    ScenePipelines.cpp
    DeviceSetup.cpp
    StartupReport.cpp)

target_include_directories(py3d_app PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")

target_link_libraries(py3d_app
    PUBLIC
        py3d_app_showcase
        py3d_memory_upload
        py3d_pipeline
        py3d_resource
        py3d_texture)
