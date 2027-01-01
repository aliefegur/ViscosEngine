#pragma once

#include "Viscos/Core/Assert.h"

#include "Viscos/Graphics/Buffer.h"
#include "Viscos/Graphics/Texture.h"
#include "Viscos/Graphics/Sampler.h"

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

	constexpr DXGI_FORMAT TranslateFormat(Texture::Format format)
	{
		switch (format)
		{
		case Texture::Format::R8_UNorm:		return DXGI_FORMAT_R8_UNORM;
		case Texture::Format::RG8_UNorm:	return DXGI_FORMAT_R8G8_UNORM;
		case Texture::Format::RGBA8_UNorm:	return DXGI_FORMAT_R8G8B8A8_UNORM;
		case Texture::Format::R32_Float:	return DXGI_FORMAT_R32_FLOAT;
		case Texture::Format::RG32_Float:	return DXGI_FORMAT_R32G32_FLOAT;
		case Texture::Format::RGBA32_Float:	return DXGI_FORMAT_R32G32B32A32_FLOAT;
		default:							return DXGI_FORMAT_UNKNOWN;
		}
	}
	constexpr D3D11_USAGE TranslateUsage(Texture::Usage usage)
	{
		switch (usage)
		{
		case Texture::Usage::Default:	return D3D11_USAGE_DEFAULT;
		case Texture::Usage::Dynamic:	return D3D11_USAGE_DYNAMIC;
		case Texture::Usage::Static:	return D3D11_USAGE_IMMUTABLE;
		default:						return D3D11_USAGE_DEFAULT;
		}
	}
	constexpr UINT TranslateCPUAccessFlags(Texture::Usage usage)
	{
		// TODO: Implement CPU access abstraction
		return usage == Texture::Usage::Dynamic ? D3D11_CPU_ACCESS_WRITE : 0u;
	}

	constexpr D3D11_FILTER TranslateFilter(Sampler::Filter minFilter, Sampler::Filter magFilter, Sampler::Filter mipFilter)
	{
		using Filter = Sampler::Filter;

		constexpr auto translate = [](Filter filter)
			{
				return filter == Filter::Linear ? D3D11_FILTER_TYPE_LINEAR : D3D11_FILTER_TYPE_POINT;
			};

		return D3D11_ENCODE_BASIC_FILTER(
			translate(minFilter), 
			translate(magFilter), 
			translate(mipFilter), 
			D3D11_FILTER_REDUCTION_TYPE_STANDARD
		);
	}
	constexpr D3D11_TEXTURE_ADDRESS_MODE TranslateTextureAddressMode(Sampler::AddressMode addressMode)
	{
		using AddressMode = Sampler::AddressMode;

		switch (addressMode)
		{
		case AddressMode::Repeat:
			return D3D11_TEXTURE_ADDRESS_WRAP;
		case AddressMode::MirroredRepeat:
			return D3D11_TEXTURE_ADDRESS_MIRROR;
		case AddressMode::ClampToEdge:
			return D3D11_TEXTURE_ADDRESS_CLAMP;
		case AddressMode::ClampToBorder:
			return D3D11_TEXTURE_ADDRESS_BORDER;
		}

		VISCOS_ASSERT(false, "Invalid texture address mode!");
		return D3D11_TEXTURE_ADDRESS_WRAP;
	}

}
