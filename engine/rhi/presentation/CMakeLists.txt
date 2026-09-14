add_library(py3d_rhi_presentation
    Surface.cpp
    Swapchain.cpp
    SwapchainSupport.cpp)

target_include_directories(py3d_rhi_presentation PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/../..")

target_link_libraries(py3d_rhi_presentation PUBLIC py3d_rhi_device)
