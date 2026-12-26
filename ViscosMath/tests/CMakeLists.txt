add_executable(ViscosMathVectorTests VectorTests.cpp)
add_executable(ViscosMathMatrixTests MatrixTests.cpp)
add_executable(ViscosMathTransformationTests TransformationTests.cpp)

target_link_libraries(ViscosMathVectorTests PRIVATE ViscosMath)
target_link_libraries(ViscosMathMatrixTests PRIVATE ViscosMath)
target_link_libraries(ViscosMathTransformationTests PRIVATE ViscosMath)

add_test(NAME Viscos.Math.VectorTests COMMAND ViscosMathVectorTests)
add_test(NAME Viscos.Math.MatrixTests COMMAND ViscosMathMatrixTests)
add_test(NAME Viscos.Math.TransformationTests COMMAND ViscosMathTransformationTests)

set_target_properties(
    ViscosMathVectorTests
    ViscosMathMatrixTests
    ViscosMathTransformationTests
    PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/tests"
)
