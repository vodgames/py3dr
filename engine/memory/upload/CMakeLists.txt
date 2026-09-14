add_library(py3d_memory_upload
    BufferUploader.cpp
    ImageUploader.cpp
    MeshBuffers.cpp
    TransferCommand.cpp)

target_include_directories(py3d_memory_upload PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/../..")

target_link_libraries(py3d_memory_upload
    PUBLIC
        py3d_geometry
        py3d_memory)
