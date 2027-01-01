#include "Sampler.h"

#include "GraphicsAPI.h"
#include "Viscos/Core/Log.h"
#include "Viscos/Platform/Direct3D/D3D11Sampler.h"

namespace Viscos {

	std::unique_ptr<Sampler> Sampler::Create(Graphics& graphics, const Description& desc)
	{
		switch (graphics.GetAPI())
		{
		case GraphicsAPI::D3D11:
			return std::make_unique<D3D11Sampler>(static_cast<D3D11Graphics&>(graphics), desc);
		case GraphicsAPI::OpenGL:
			VSCS_CORE_ERROR("Cannot create sampler: Viscos Engine currently does not support OpenGL for samplers!");
			break;
		case GraphicsAPI::D3D12:
			VSCS_CORE_ERROR("Cannot create sampler: Viscos Engine currently does not support Direct3D 12 for samplers!");
			break;
		case GraphicsAPI::Vulkan:
			VSCS_CORE_ERROR("Cannot create sampler: Viscos Engine currently does not support Vulkan for samplers!");
			break;
		case GraphicsAPI::None:
			VSCS_CORE_ERROR("Cannot create sampler: GraphicsAPI is NONE!");
			break;
		}

		return nullptr;
	}

}
