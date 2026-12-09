# Find HLSL compiler
find_program(VISCOS_FXC_EXECUTABLE
	NAMES fxc.exe fxc
	HINTS
		"C:/Program Files (x86)/Windows Kits/10/bin/${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION}/x64"
        "$ENV{WindowsSdkDir}/bin/$ENV{WindowsSDKVersion}/x64"
	REQUIRED
)

message(STATUS "FXC Compiler: ${VISCOS_FXC_EXECUTABLE}")

# Function used to add HLSL source into compile targets
function(viscos_compile_hlsl TARGET SOURCE PROFILE)
	get_filename_component(SHADER_NAME "${SOURCE}" NAME_WLE)

	set(OUTPUT_DIR "${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/res/Shaders")
	set(OUTPUT_FILE "${OUTPUT_DIR}/${SHADER_NAME}.cso")

	add_custom_command(
		OUTPUT "${OUTPUT_FILE}"
		COMMAND ${CMAKE_COMMAND} -E make_directory "${OUTPUT_DIR}"
		COMMAND "${VISCOS_FXC_EXECUTABLE}" /T "${PROFILE}" /E main /nologo /Fo "${OUTPUT_FILE}" "${SOURCE}"
		DEPENDS "${SOURCE}"
		COMMENT "Compiling HLSL: ${SHADER_NAME}"
		VERBATIM
	)

	set_source_files_properties("${SOURCE}" PROPERTIES HEADER_FILE_ONLY TRUE)

	target_sources(${TARGET} PRIVATE "${SOURCE}" "${OUTPUT_FILE}")
endfunction()
