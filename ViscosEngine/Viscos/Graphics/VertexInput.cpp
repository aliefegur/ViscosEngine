#include "VertexInput.h"
#include "Graphics.h"
#include "Viscos/Core/Log.h"
#include "Viscos/Platform/OpenGL/OpenGLVertexInput.h"
#include "Viscos/Platform/Direct3D/D3D11VertexInput.h"

namespace Viscos {

	void VertexInput::SetIndexBuffer(IndexBuffer& buffer)
	{
		m_IndexBuffer = &buffer;
	}
	
	const IndexBuffer& VertexInput::GetIndexBuffer() const
	{
		return *m_IndexBuffer;
	}

	std::unique_ptr<VertexInput> VertexInput::Create(Graphics& graphics)
	{
		switch (Graphics::GetAPI())
		{
		case GraphicsAPI::None:
			VSCS_CORE_ERROR("Failed to create Vertex Input: current GraphicsAPI is NONE!");
			break;
		case GraphicsAPI::OpenGL:
			return std::make_unique<OpenGLVertexInput>();
		case GraphicsAPI::D3D11:
			return std::make_unique <D3D11VertexInput>(static_cast<D3D11Graphics&>(graphics));
		case GraphicsAPI::D3D12:
			VSCS_CORE_ERROR("Failed to create Vertex Input: currently Viscos Engine does not support Direct3D 12!");
			break;
		case GraphicsAPI::Vulkan:
			VSCS_CORE_ERROR("Failed to create Vertex Input: currently Viscos Engine does not support Vulkan!");
			break;
		}

		return nullptr;
	}

}
