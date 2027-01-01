project(Sandbox)

add_executable(${PROJECT_NAME} "main.cpp")

target_link_libraries(${PROJECT_NAME} PRIVATE ViscosEngine)

# Post-build commands
add_custom_command(	TARGET ${PROJECT_NAME} POST_BUILD
					COMMAND ${CMAKE_COMMAND} -E copy_directory
					${CMAKE_CURRENT_SOURCE_DIR}/res/
					${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/res/
					)
