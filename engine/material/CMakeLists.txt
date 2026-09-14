add_library(py3d_material
    Material.cpp
    MaterialLibrary.cpp)

target_include_directories(py3d_material PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")

target_link_libraries(py3d_material
    PUBLIC
        py3d_binding
        py3d_math)
