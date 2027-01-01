cmake_minimum_required (VERSION 3.10)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin-int/$<CONFIG>")

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("ViscosEngine")
include(CTest)

if(WIN32)
    include(cmake/CompileHLSL.cmake)
endif()

# External libraries
add_subdirectory("ThirdParty/glad")
add_subdirectory("ThirdParty/spdlog")
add_subdirectory("ThirdParty/stb")

# Include sub-projects.
add_subdirectory ("ViscosMath")
add_subdirectory ("ViscosEngine")
add_subdirectory ("Sandbox")
