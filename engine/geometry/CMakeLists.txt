add_library(py3d_geometry
    MeshBounds.cpp
    MeshVertex.cpp
    ObjFaceVertex.cpp
    ObjParser.cpp)

target_include_directories(py3d_geometry PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")

target_link_libraries(py3d_geometry
    PUBLIC
        py3d_math
        py3d_pipeline)
