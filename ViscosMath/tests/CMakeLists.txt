add_executable(ViscosMathVectorTests VectorTests.cpp)
add_executable(ViscosMathMatrixTests MatrixTests.cpp)

target_link_libraries(ViscosMathVectorTests PRIVATE ViscosMath)
target_link_libraries(ViscosMathMatrixTests PRIVATE ViscosMath)

add_test(	NAME Viscos.Math.VectorTests
			COMMAND ViscosMathVectorTests
)
add_test(	NAME Viscos.Math.MatrixTests
			COMMAND ViscosMathMatrixTests
)

set_target_properties(
    ViscosMathVectorTests
    ViscosMathMatrixTests
    PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/tests"
)
