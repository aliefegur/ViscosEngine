#include <Viscos/Viscos.h>
#include <Viscos/Core/EntryPoint.h>
#include <Viscos/Graphics/VertexInput.h>
#include <Viscos/Graphics/VertexBuffer.h>
#include <Viscos/Graphics/IndexBuffer.h>
#include <Viscos/Graphics/ShaderProgram.h>
#include <Viscos/Math/Vector.h>
#include <Viscos/Math/Transformations.h>

using namespace Viscos;
using namespace Viscos::Math;

struct Vertex
{
	Vector3 Position;
	Vector2 TexCoords;
};
static Vertex vertices[] = {
	{ { -0.5f, -0.5f, 0.0f }, { 0.0f, 0.0f } },
	{ {  0.5f, -0.5f, 0.0f }, { 1.0f, 0.0f } },
	{ {  0.5f,  0.5f, 0.0f }, { 1.0f, 1.0f } },
	{ { -0.5f,  0.5f, 0.0f }, { 0.0f, 1.0f } },
};
static uint16_t indices[] = { 0, 2, 1, 0, 3, 2 };

static uint32_t pixels[] = { 0xff0000ff, 0xff00ff00, 0xffff0000, 0xff00ffff };

class TestLayer : public Viscos::Layer
{
public:
	TestLayer(const std::string& name) : Layer(name)
	{
	}

	void OnAttach() override
	{
		VSCS_INFO("{} attached", GetName());

		// Load shaders
		m_VertexShader = Renderer::CreateShaderFromFile(Shader::Stage::Vertex, "res/Shaders/Solid2DVS.cso");
		m_PixelShader = Renderer::CreateShaderFromFile(Shader::Stage::Pixel, "res/Shaders/Solid2DPS.cso");

		/*m_VertexShader = Renderer::CreateShaderFromFile(Shader::Stage::Vertex, "res/GLShaders/Triangle.vert");
		m_PixelShader = Renderer::CreateShaderFromFile(Shader::Stage::Pixel, "res/GLShaders/Triangle.frag");*/
		
		// Create shader program
		m_ShaderProgram = Renderer::CreateShaderProgram();
		m_ShaderProgram->Attach(m_VertexShader);
		m_ShaderProgram->Attach(m_PixelShader);

		// Link the program
		m_ShaderProgram->Link();

		// Create buffers
		m_IndexBuffer = Renderer::CreateIndexBuffer(indices, sizeof(indices), Buffer::Usage::Static, IndexBuffer::Type::Uint16);
		m_VertexBuffer = Renderer::CreateVertexBuffer(vertices, sizeof(vertices), Buffer::Usage::Static);
		
		// Vertex buffer layout
		VertexBufferLayout vertexLayout(
			sizeof(Vertex),
			std::initializer_list<VertexAttribute>{
				{ VertexAttribute::Type::Float32, 3, 0, false, 0, 0, "Position" },
				{ VertexAttribute::Type::Float32, 2, sizeof(Vector3), false, 0, 0, "TEXCOORD"}
			}
		);

		// Create vertex input
		m_VertexInput = Renderer::CreateVertexInput();
		m_VertexInput->AddVertexBuffer(*m_VertexBuffer, vertexLayout);
		m_VertexInput->SetIndexBuffer(*m_IndexBuffer);
		m_VertexInput->Build(*m_VertexShader);

		// Create constant buffers
		m_ModelTransformBuffer = Renderer::CreateConstantBuffer(&m_ModelMatrix, sizeof(m_ModelMatrix), Buffer::Usage::Dynamic);
		m_CameraTransformBuffer = Renderer::CreateConstantBuffer(&m_ProjectionMatrix, sizeof(m_ProjectionMatrix), Buffer::Usage::Dynamic);

		// Load texture
		auto containerImage = ImageLoader::Load("res/Textures/container.jpg");
		m_Texture = Renderer::CreateTexture2D(containerImage.Width, containerImage.Height, Texture::Format::RGBA8_UNorm, Texture::Usage::Default, containerImage.Pixels.data(), containerImage.Pixels.size());
		
		// Create sampler
		Sampler::Description sd;
		m_Sampler = Renderer::CreateSampler(sd);
	}

	void OnDetach() override
	{
		VSCS_INFO("{} detached", GetName());
	}

	void OnEvent(Event& e) override
	{
		if (e.GetEventType() == EventType::WindowResize)
		{
			const auto& _e = static_cast<WindowResizeEvent&>(e);
			const float aspectRatio = static_cast<float>(_e.GetWidth()) / static_cast<float>(_e.GetHeight());
			m_ProjectionMatrix = Math::Orthographic(-aspectRatio, aspectRatio, -1.0f, 1.0f, 0.0f, 1.0f);
			m_CameraTransformBuffer->SetData(&m_ProjectionMatrix, sizeof(m_ProjectionMatrix), 0u);
		}
	}

	void OnUpdate() override
	{
		m_ModelMatrix *= Math::RotateZ(Time::DeltaTime() * 0.32f);
		m_ModelTransformBuffer->SetData(&m_ModelMatrix, sizeof(m_ModelMatrix), 0u);
	}

	void OnRender() override
	{
		Renderer::Clear(0.7f, 0.4f, 1.0f);

		m_ShaderProgram->Bind();
		m_VertexInput->Bind();
		m_ModelTransformBuffer->Bind(Shader::Stage::Vertex, 0u);
		m_CameraTransformBuffer->Bind(Shader::Stage::Vertex, 1u);

		m_Texture->Bind(Shader::Stage::Pixel, 0u);
		m_Sampler->Bind(Shader::Stage::Pixel, 0u);

		Renderer::DrawIndexed(*m_VertexInput);
	}

private:
	std::shared_ptr<Shader> m_VertexShader, m_PixelShader;
	std::unique_ptr<ShaderProgram> m_ShaderProgram;
	std::unique_ptr<VertexInput> m_VertexInput;
	std::unique_ptr<VertexBuffer> m_VertexBuffer;
	std::unique_ptr<IndexBuffer> m_IndexBuffer;
	std::unique_ptr<ConstantBuffer> m_ModelTransformBuffer;
	std::unique_ptr<ConstantBuffer> m_CameraTransformBuffer;
	std::unique_ptr<Texture2D> m_Texture;
	std::unique_ptr<Sampler> m_Sampler;

	Math::Matrix4 m_ModelMatrix = Math::Matrix4::Identity();
	Math::Matrix4 m_ProjectionMatrix = Math::Orthographic(-(1280.0f / 720.0f), (1280.0f / 720.0f), -1.0f, 1.0f, 0.0f, 1.0f);
};

class Sandbox : public Viscos::Application
{
public:
	Sandbox(const ApplicationSpecification& as) : Application(as)
	{
		auto testLayer = std::make_unique<TestLayer>("Gameplay");

		PushLayer(std::move(testLayer));
	}
};

Application* Viscos::CreateApplication()
{
	ApplicationSpecification as{};
	as.Name = "Viscos Engine Sandbox";
	as.GraphicsBackend = GraphicsAPI::D3D11;

	return new Sandbox(as);
}
