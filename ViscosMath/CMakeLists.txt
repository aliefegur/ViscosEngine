project(ViscosMath)

add_library(ViscosMath INTERFACE)

target_sources(ViscosMath PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
        ${CMAKE_CURRENT_SOURCE_DIR}/src
    FILES
        src/Viscos/Math/Vector.h
)

target_include_directories(ViscosMath INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/src)
