#include "Renderer.h"
#include "RendererAPI.h"
#include "Viscos/Core/Assert.h"

#define ASSERT_GFX() VISCOS_ASSERT(s_Graphics != nullptr, "Renderer is not initialized")

namespace Viscos {

	static RendererAPI* s_RendererAPI = nullptr;
	static Graphics* s_Graphics = nullptr;

	void Renderer::Initialize(Graphics& graphics)
	{
		s_Graphics = &graphics;
		s_RendererAPI = RendererAPI::Create(graphics);
	}

	void Renderer::Shutdown()
	{
		delete s_RendererAPI;
		s_RendererAPI = nullptr;
	}

	void Renderer::Clear(float red, float green, float blue, float alpha)
	{
		s_RendererAPI->Clear(red, green, blue, alpha);
	}

	void Renderer::DrawIndexed(const VertexInput& input)
	{
		s_RendererAPI->DrawIndexed(input);
	}

	void Renderer::SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height)
	{
		s_RendererAPI->SetViewport(x, y, width, height);
	}

	std::unique_ptr<VertexBuffer> Renderer::CreateVertexBuffer(const void* data, size_t size, Buffer::Usage usage)
	{
		ASSERT_GFX();
		return VertexBuffer::Create(*s_Graphics, data, size, usage);
	}

	std::unique_ptr<IndexBuffer> Renderer::CreateIndexBuffer(const void* data, size_t size, Buffer::Usage usage, IndexBuffer::Type type)
	{
		ASSERT_GFX();
		return IndexBuffer::Create(*s_Graphics, data, size, usage, type);
	}

	std::unique_ptr<ConstantBuffer> Renderer::CreateConstantBuffer(const void* data, size_t size, Buffer::Usage usage)
	{
		ASSERT_GFX();
		return ConstantBuffer::Create(*s_Graphics, size, usage, data);
	}

	std::shared_ptr<Shader> Renderer::CreateShaderFromFile(Shader::Stage stage, const std::filesystem::path& path)
	{
		return Shader::CreateFromFile(*s_Graphics, stage, path);
	}

	std::unique_ptr<ShaderProgram> Renderer::CreateShaderProgram()
	{
		return ShaderProgram::Create(*s_Graphics);
	}

	std::unique_ptr<VertexInput> Renderer::CreateVertexInput()
	{
		return VertexInput::Create(*s_Graphics);
	}

	std::unique_ptr<Texture2D> Renderer::CreateTexture2D(uint32_t width, uint32_t height, Texture::Format format, Texture::Usage usage, const void* data, size_t size)
	{
		return Texture2D::Create(*s_Graphics, width, height, format, usage, data, size);
	}

	std::unique_ptr<Sampler> Renderer::CreateSampler(const Sampler::Description& description)
	{
		return Sampler::Create(*s_Graphics, description);
	}
	
}
