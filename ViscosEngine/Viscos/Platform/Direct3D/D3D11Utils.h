#pragma once

#include "Viscos/Graphics/Buffer.h"

namespace Viscos::Utils {

	constexpr D3D11_USAGE TranslateUsage(Buffer::Usage usage) noexcept
	{
		switch (usage)
		{
		case Buffer::Usage::Default:
			return D3D11_USAGE_DEFAULT;
		case Buffer::Usage::Static:
			return D3D11_USAGE_DEFAULT;
		case Buffer::Usage::Dynamic:
			return D3D11_USAGE_DYNAMIC;
		default:
			return D3D11_USAGE_DEFAULT;
		}
	}

	constexpr UINT TranslateCPUAccessFlags(Buffer::Usage usage) noexcept
	{
		// TODO: Implement CPU access abstraction
		return usage == Buffer::Usage::Dynamic ? D3D11_CPU_ACCESS_WRITE : 0u;
	}

}
