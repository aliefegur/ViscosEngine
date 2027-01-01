#include "Texture.h"

#include "GraphicsAPI.h"
#include "Viscos/Core/Log.h"
#include "Viscos/Platform/Direct3D/D3D11Texture.h"

namespace Viscos {

	std::unique_ptr<Texture2D> Texture2D::Create(Graphics& graphics, uint32_t width, uint32_t height, Format format, Usage usage, const void* data, size_t size)
	{
		switch (graphics.GetAPI())
		{
		case GraphicsAPI::D3D11:
			return std::make_unique<D3D11Texture2D>(static_cast<D3D11Graphics&>(graphics), width, height, format, usage, data, size);
		case GraphicsAPI::OpenGL:
			VSCS_CORE_ERROR("Cannot create Texture 2D: Viscos Engine currently does not support OpenGL for 2D textures!");
			break;
		case GraphicsAPI::D3D12:
			VSCS_CORE_ERROR("Cannot create Texture 2D: Viscos Engine currently does not support Direct3D 12 for 2D textures!");
			break;
		case GraphicsAPI::Vulkan:
			VSCS_CORE_ERROR("Cannot create Texture 2D: Viscos Engine currently does not support Vulkan for 2D textures!");
			break;
		case GraphicsAPI::None:
			VSCS_CORE_ERROR("Failed to create Texture 2D: current GraphicsAPI is NONE!");
			break;
		}

		return nullptr;
	}

}
