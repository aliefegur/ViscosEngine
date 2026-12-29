#include "ConstantBuffer.h"
#include "Viscos/Core/Log.h"
#include "Viscos/Platform/Direct3D/D3D11ConstantBuffer.h"

namespace Viscos {

	std::unique_ptr<ConstantBuffer> ConstantBuffer::Create(Graphics& graphics, size_t size, Usage usage, const void* data)
	{
		switch (Graphics::GetAPI())
		{
		case GraphicsAPI::None:
			VSCS_CORE_ERROR("Failed to create constant buffer: current GraphicsAPI is NONE!");
			break;
		case GraphicsAPI::OpenGL:
			VSCS_CORE_ERROR("Failed to create constant buffer: currently Viscos Engine does not support OpenGL for constant buffer!");
			break;
		case GraphicsAPI::D3D11:
			return std::make_unique<D3D11ConstantBuffer>(static_cast<D3D11Graphics&>(graphics), size, usage, data);
		case GraphicsAPI::D3D12:
			VSCS_CORE_ERROR("Failed to create constant buffer: currently Viscos Engine does not support Direct3D 12 for constant buffer!");
			break;
		case GraphicsAPI::Vulkan:
			VSCS_CORE_ERROR("Failed to create constant buffer: currently Viscos Engine does not support Vulkan for constant buffer!");
			break;
		}

		return nullptr;
	}

}
