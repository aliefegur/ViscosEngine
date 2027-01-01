#include "D3D11Texture.h"
#include "D3D11Utils.h"
#include "D3D11Check.h"
#include "Viscos/Core/Assert.h"

namespace Viscos {

	D3D11Texture2D::D3D11Texture2D(D3D11Graphics& graphics, uint32_t width, uint32_t height, Format format, Usage usage, const void* data, size_t size)
		:
		Texture2D(width, height, format, usage), m_Graphics(graphics)
	{
		// Texture descriptor
		D3D11_TEXTURE2D_DESC td{};
		td.Width = width;
		td.Height = height;
		td.Format = Utils::TranslateFormat(format);
		td.MipLevels = 1;	// TODO: Mipmap support
		td.ArraySize = 1;	// No texture arrays
		td.SampleDesc.Count = 1;	// TODO: Multisampling support
		td.SampleDesc.Quality = 0;
		td.Usage = Utils::TranslateUsage(usage);
		td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
		td.CPUAccessFlags = Utils::TranslateCPUAccessFlags(usage);
		td.MiscFlags = 0;

		// Size of a row
		const size_t rowPitch = static_cast<size_t>(width) * GetBytesPerTexel(format);
		
		// Subresource data
		D3D11_SUBRESOURCE_DATA sd{};
		sd.pSysMem = data;
		sd.SysMemPitch = static_cast<UINT>(rowPitch);
		sd.SysMemSlicePitch = 0;

		// Create texture
		VISCOS_D3D11_CHECK_GFX(m_Graphics.GetDevice()->CreateTexture2D(&td, &sd, m_Texture.GetAddressOf()), m_Graphics);
		// Create shader resource view
		VISCOS_D3D11_CHECK_GFX(m_Graphics.GetDevice()->CreateShaderResourceView(m_Texture.Get(), nullptr, m_SRV.GetAddressOf()), m_Graphics);
	}

	void D3D11Texture2D::Bind(Shader::Stage stage, uint32_t slot)
	{
		auto context = m_Graphics.GetContext();

		switch (stage)
		{
		case Shader::Stage::Vertex:
			context->VSSetShaderResources(slot, 1, m_SRV.GetAddressOf());
			break;
		case Shader::Stage::Pixel:
			context->PSSetShaderResources(slot, 1, m_SRV.GetAddressOf());
			break;
		default:
			VISCOS_ASSERT(false, "Invalid shader stage!");
			break;
		}
	}

	void D3D11Texture2D::SetData(const void* data, size_t size)
	{
		VISCOS_ASSERT(GetUsage() != Usage::Static, "Cannot update a static texture!");

		const size_t rowPitch = static_cast<size_t>(GetWidth()) * GetBytesPerTexel(GetFormat());
		const size_t expectedSize = rowPitch * GetHeight();
		
		VISCOS_ASSERT(data != nullptr && size == expectedSize, "Invalid texture data!");

		auto context = m_Graphics.GetContext();

		switch (GetUsage())
		{
		case Usage::Default:
		{
			context->UpdateSubresource(
				m_Texture.Get(),
				0u,
				nullptr,
				data,
				static_cast<UINT>(rowPitch),
				0u
			);
			break;
		}
			
		case Usage::Dynamic:
		{
			D3D11_MAPPED_SUBRESOURCE mapped{};

			VISCOS_D3D11_CHECK_GFX(context->Map(m_Texture.Get(), 0u, D3D11_MAP_WRITE_DISCARD, 0u, &mapped), m_Graphics);
			
			auto src = static_cast<const std::byte*>(data);
			auto dst = static_cast<std::byte*>(mapped.pData);

			for (uint32_t y = 0; y < GetHeight(); ++y)
			{
				std::memcpy(dst + y * static_cast<size_t>(mapped.RowPitch), src + y * rowPitch, rowPitch);
			}

			context->Unmap(m_Texture.Get(), 0u);

			break;
		}
		}
	}

}
