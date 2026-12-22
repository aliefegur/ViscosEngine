#include <Viscos/Viscos.h>
#include <Viscos/Core/EntryPoint.h>
#include <Viscos/Graphics/VertexInput.h>
#include <Viscos/Graphics/VertexBuffer.h>
#include <Viscos/Graphics/IndexBuffer.h>
#include <Viscos/Graphics/ShaderProgram.h>
#include <Viscos/Math/Vector.h>

using namespace Viscos;
using namespace Viscos::Math;

static Vector3 vertices[] = {
	{ -0.5f, -0.5f, 0.0f },
	{  0.5f, -0.5f, 0.0f },
	{  0.0f,  0.5f, 0.0f },
};
static uint16_t indices[] = { 0, 2, 1 };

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
			3 * sizeof(float), 
			std::initializer_list<VertexAttribute>{
				{ VertexAttribute::Type::Float32, 3, 0, false, 0, 0, "Position" }
			}
		);

		// Create vertex input
		m_VertexInput = Renderer::CreateVertexInput();
		m_VertexInput->AddVertexBuffer(*m_VertexBuffer, vertexLayout);
		m_VertexInput->SetIndexBuffer(*m_IndexBuffer);
		m_VertexInput->Build(*m_VertexShader);
	}

	void OnDetach() override
	{
		VSCS_INFO("{} detached", GetName());
	}

	void OnEvent(Event& e) override
	{
	}

	void OnRender() override
	{
		Renderer::Clear(0.20241023f);

		m_ShaderProgram->Bind();
		m_VertexInput->Bind();

		Renderer::DrawIndexed(*m_VertexInput);
	}

private:
	std::shared_ptr<Shader> m_VertexShader, m_PixelShader;
	std::unique_ptr<ShaderProgram> m_ShaderProgram;
	std::unique_ptr<VertexInput> m_VertexInput;
	std::unique_ptr<VertexBuffer> m_VertexBuffer;
	std::unique_ptr<IndexBuffer> m_IndexBuffer;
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
