add_executable(ViscosMathTests
	VectorTests.cpp
)

target_link_libraries(ViscosMathTests PRIVATE ViscosMath)

add_test(	NAME Viscos.Math.VectorTests
			COMMAND ViscosMathTests
)
