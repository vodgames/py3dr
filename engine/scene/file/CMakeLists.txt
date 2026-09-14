add_library(py3d_scene_file
    CameraSection.cpp
    JsonFields.cpp
    LightingSection.cpp
    SceneFile.cpp)

target_include_directories(py3d_scene_file PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/../..")

target_link_libraries(py3d_scene_file
    PUBLIC
        py3d_scene
    PRIVATE
        nlohmann_json::nlohmann_json)
