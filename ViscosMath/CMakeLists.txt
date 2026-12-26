project(ViscosMath)

add_library(ViscosMath INTERFACE)

target_compile_features(ViscosMath INTERFACE cxx_std_20)

target_sources(ViscosMath PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
        ${CMAKE_CURRENT_SOURCE_DIR}/src
    FILES
        src/Viscos/Math/Vector.h
        src/Viscos/Math/Matrix.h
        src/Viscos/Math/Transformations.h)

target_include_directories(ViscosMath INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/src)

if (BUILD_TESTING)
    add_subdirectory(tests)
endif ()
