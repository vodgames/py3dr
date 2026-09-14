add_library(py3d_platform
    FrameClock.cpp
    InputReader.cpp
    Window.cpp
    WindowSystem.cpp)

target_include_directories(py3d_platform PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")

target_link_libraries(py3d_platform
    PUBLIC
        py3d_rhi
    PRIVATE
        glfw)
