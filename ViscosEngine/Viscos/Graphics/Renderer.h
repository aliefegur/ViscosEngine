#pragma once

#include "Viscos/Core/API.h"
#include "VertexInput.h"
#include "Graphics.h"
#include "Shader.h"
#include "ShaderProgram.h"
#include "ConstantBuffer.h"
#include "Texture.h"
#include "Sampler.h"

#include <memory>
#include <filesystem>

namespace Viscos {

	class VISCOS_API Renderer
	{
	public:
		static void Initialize(Graphics& graphics);
		static void Shutdown();

		static void Clear(float red = 0.0f, float green = 0.0f, float blue = 0.0f, float alpha = 1.0f);

		static void DrawIndexed(const VertexInput& input);

		static void SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height);

		static std::unique_ptr<VertexBuffer> CreateVertexBuffer(const void* data, size_t size, Buffer::Usage usage);
		static std::unique_ptr<IndexBuffer> CreateIndexBuffer(const void* data, size_t size, Buffer::Usage usage, IndexBuffer::Type type);
		static std::unique_ptr<ConstantBuffer> CreateConstantBuffer(const void* data, size_t size, Buffer::Usage usage);
		static std::shared_ptr<Shader> CreateShaderFromFile(Shader::Stage stage, const std::filesystem::path& path);
		static std::unique_ptr<ShaderProgram> CreateShaderProgram();
		static std::unique_ptr<VertexInput> CreateVertexInput();
		static std::unique_ptr<Texture2D> CreateTexture2D(uint32_t width, uint32_t height, Texture::Format format, Texture::Usage usage, const void* data, size_t size);
		static std::unique_ptr<Sampler> CreateSampler(const Sampler::Description& description);
	};

}
