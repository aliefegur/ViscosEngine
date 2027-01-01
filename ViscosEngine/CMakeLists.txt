cmake_minimum_required(VERSION 3.23)

option(VISCOS_BUILD_SHARED "Build ViscosEngine as a shared library (.dll/.so)" ON)

# Shared / Static build
if(VISCOS_BUILD_SHARED)
    add_library(ViscosEngine SHARED)
    target_compile_definitions(ViscosEngine PRIVATE VISCOS_BUILD_DLL)
else()
    add_library(ViscosEngine STATIC)
    target_compile_definitions(ViscosEngine PUBLIC VISCOS_STATIC)
endif()

target_compile_features(ViscosEngine PUBLIC cxx_std_20)
set_target_properties(ViscosEngine PROPERTIES
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

# Platform definitions
if(WIN32)
    target_compile_definitions(ViscosEngine PUBLIC VISCOS_PLATFORM_WINDOWS)
elseif(ANDROID)
    target_compile_definitions(ViscosEngine PUBLIC VISCOS_PLATFORM_ANDROID)
elseif(IOS)
    target_compile_definitions(ViscosEngine PUBLIC VISCOS_PLATFORM_IOS)
elseif(UNIX AND NOT APPLE)
    target_compile_definitions(ViscosEngine PUBLIC VISCOS_PLATFORM_LINUX)
elseif(APPLE)
    target_compile_definitions(ViscosEngine PUBLIC VISCOS_PLATFORM_MACOS)
endif()

# Source filles
target_sources(ViscosEngine 
    PRIVATE 
        viscos_pch.h
        Viscos/Core/Application.cpp
        Viscos/Core/Exception.cpp
        Viscos/Core/LayerStack.cpp
        Viscos/Core/Log.cpp
        Viscos/Core/Time.cpp
        Viscos/Core/Window.cpp

        Viscos/Input/Input.cpp
        Viscos/Input/KeyCode.cpp

        Viscos/Events/Event.cpp

        Viscos/Graphics/Buffer.cpp
        Viscos/Graphics/ConstantBuffer.cpp
        Viscos/Graphics/Graphics.cpp
        Viscos/Graphics/Renderer.cpp
        Viscos/Graphics/RendererAPI.cpp
        Viscos/Graphics/Shader.cpp
        Viscos/Graphics/ShaderProgram.cpp
        Viscos/Graphics/IndexBuffer.cpp
        Viscos/Graphics/VertexBuffer.cpp
        Viscos/Graphics/VertexBufferLayout.cpp
        Viscos/Graphics/VertexInput.cpp
        Viscos/Graphics/Texture.cpp
        Viscos/Graphics/Sampler.cpp

        Viscos/Platform/OpenGL/OpenGLGraphics.cpp
        Viscos/Platform/OpenGL/OpenGLRendererAPI.cpp
        Viscos/Platform/OpenGL/OpenGLShader.cpp
        Viscos/Platform/OpenGL/OpenGLShaderProgram.cpp
        Viscos/Platform/OpenGL/OpenGLIndexBuffer.cpp
        Viscos/Platform/OpenGL/OpenGLVertexBuffer.cpp
        Viscos/Platform/OpenGL/OpenGLVertexInput.cpp

        Viscos/Resources/ImageLoader.cpp

    PRIVATE FILE_SET internal_headers
    TYPE HEADERS
        FILES
            Viscos/Platform/OpenGL/OpenGLGraphics.h
            Viscos/Platform/OpenGL/OpenGLRendererAPI.h
            Viscos/Platform/OpenGL/OpenGLShader.h
            Viscos/Platform/OpenGL/OpenGLShaderProgram.h
            Viscos/Platform/OpenGL/OpenGLIndexBuffer.h
            Viscos/Platform/OpenGL/OpenGLVertexBuffer.h
            Viscos/Platform/OpenGL/OpenGLVertexInput.h

            Viscos/Platform/Windows/Win32Window.h

    PUBLIC FILE_SET HEADERS
        FILES 
            Viscos/Viscos.h

            Viscos/Core/API.h
            Viscos/Core/Application.h
            Viscos/Core/ApplicationSpecification.h
            Viscos/Core/Assert.h
            Viscos/Core/EntryPoint.h
            Viscos/Core/Exception.h
            Viscos/Core/Layer.h
            Viscos/Core/LayerStack.h
            Viscos/Core/Log.h
            Viscos/Core/MessageDialog.h
            Viscos/Core/Time.h
            Viscos/Core/Window.h

            Viscos/Input/Input.h
            Viscos/Input/KeyCode.h

            Viscos/Events/AppEvents.h
            Viscos/Events/Event.h
            Viscos/Events/WindowEvents.h
            Viscos/Events/KeyEvents.h
            Viscos/Events/MouseEvents.h

            Viscos/Graphics/Buffer.h
            Viscos/Graphics/ConstantBuffer.h
            Viscos/Graphics/Graphics.h
            Viscos/Graphics/GraphicsAPI.h
            Viscos/Graphics/IndexBuffer.h
            Viscos/Graphics/Renderer.h
            Viscos/Graphics/RendererAPI.h
            Viscos/Graphics/Shader.h
            Viscos/Graphics/ShaderProgram.h
            Viscos/Graphics/Vertex.h
            Viscos/Graphics/VertexBuffer.h
            Viscos/Graphics/VertexBufferLayout.h
            Viscos/Graphics/VertexInput.h
            Viscos/Graphics/Texture.h 
            Viscos/Graphics/Sampler.h

            Viscos/Resources/ImageData.h 
            Viscos/Resources/ImageLoader.h)

 if (WIN32)
    # Win32 Sources
    target_sources(ViscosEngine PRIVATE
        Viscos/Platform/Windows/Win32MessageDialog.cpp
        Viscos/Platform/Windows/Win32Window.cpp

        Viscos/Platform/Direct3D/D3D11Graphics.h
        Viscos/Platform/Direct3D/D3D11Graphics.cpp
        Viscos/Platform/Direct3D/D3D11Exception.h 
        Viscos/Platform/Direct3D/D3D11Exception.cpp
        Viscos/Platform/Direct3D/D3D11Diagnostics.h
        Viscos/Platform/Direct3D/D3D11Diagnostics.cpp
        Viscos/Platform/Direct3D/D3D11Check.h
        Viscos/Platform/Direct3D/D3D11RendererAPI.h
        Viscos/Platform/Direct3D/D3D11RendererAPI.cpp 
        Viscos/Platform/Direct3D/D3D11Buffer.h 
        Viscos/Platform/Direct3D/D3D11Buffer.cpp
        Viscos/Platform/Direct3D/D3D11VertexBuffer.h 
        Viscos/Platform/Direct3D/D3D11VertexBuffer.cpp
        Viscos/Platform/Direct3D/D3D11IndexBuffer.h 
        Viscos/Platform/Direct3D/D3D11IndexBuffer.cpp
        Viscos/Platform/Direct3D/D3D11Shader.h 
        Viscos/Platform/Direct3D/D3D11Shader.cpp
        Viscos/Platform/Direct3D/D3D11ShaderProgram.h 
        Viscos/Platform/Direct3D/D3D11ShaderProgram.cpp
        Viscos/Platform/Direct3D/D3D11VertexInput.h
        Viscos/Platform/Direct3D/D3D11VertexInput.cpp 
        Viscos/Platform/Direct3D/D3D11ConstantBuffer.h 
        Viscos/Platform/Direct3D/D3D11ConstantBuffer.cpp 
        Viscos/Platform/Direct3D/D3D11Utils.h 
        Viscos/Platform/Direct3D/D3D11Texture.h 
        Viscos/Platform/Direct3D/D3D11Texture.cpp 
        Viscos/Platform/Direct3D/D3D11Sampler.h
        Viscos/Platform/Direct3D/D3D11Sampler.cpp)

    # D3D11 Shader sources
    viscos_compile_hlsl(ViscosEngine ${CMAKE_CURRENT_SOURCE_DIR}/Viscos/Platform/Direct3D/HLSL/Solid2DPS.hlsl ps_5_0)
    viscos_compile_hlsl(ViscosEngine ${CMAKE_CURRENT_SOURCE_DIR}/Viscos/Platform/Direct3D/HLSL/Solid2DVS.hlsl vs_5_0)

    target_link_libraries(ViscosEngine PRIVATE d3d11 d3dcompiler dxgi)
 endif()

# Incude directories
target_include_directories(ViscosEngine 
    PUBLIC 
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include>
)

target_precompile_headers(ViscosEngine PRIVATE viscos_pch.h)

target_link_libraries(ViscosEngine PUBLIC spdlog::spdlog ViscosMath)
target_link_libraries(ViscosEngine PRIVATE glad opengl32 stb)

# Post-build commands
add_custom_command(	TARGET ${PROJECT_NAME} POST_BUILD
					COMMAND ${CMAKE_COMMAND} -E copy_directory
					${CMAKE_SOURCE_DIR}/${PROJECT_NAME}/res/
					${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/res/
					)
