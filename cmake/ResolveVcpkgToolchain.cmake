if(DEFINED CMAKE_TOOLCHAIN_FILE)
    return()
endif()

set(vcpkg_relative_toolchain "scripts/buildsystems/vcpkg.cmake")
set(vcpkg_candidate_roots "")

if(DEFINED ENV{VCPKG_ROOT})
    list(APPEND vcpkg_candidate_roots "$ENV{VCPKG_ROOT}")
endif()

file(GLOB vcpkg_visual_studio_roots
    "$ENV{ProgramFiles}/Microsoft Visual Studio/*/*/VC/vcpkg"
    "$ENV{ProgramFiles\(x86\)}/Microsoft Visual Studio/*/*/VC/vcpkg")
list(APPEND vcpkg_candidate_roots ${vcpkg_visual_studio_roots})

foreach(vcpkg_root IN LISTS vcpkg_candidate_roots)
    if(EXISTS "${vcpkg_root}/${vcpkg_relative_toolchain}")
        set(CMAKE_TOOLCHAIN_FILE "${vcpkg_root}/${vcpkg_relative_toolchain}"
            CACHE FILEPATH "vcpkg toolchain file")
        message(STATUS "vcpkg toolchain: ${CMAKE_TOOLCHAIN_FILE}")
        return()
    endif()
endforeach()

message(FATAL_ERROR
    "vcpkg not found. Set VCPKG_ROOT, or pass "
    "-DCMAKE_TOOLCHAIN_FILE=<vcpkg>/scripts/buildsystems/vcpkg.cmake")
