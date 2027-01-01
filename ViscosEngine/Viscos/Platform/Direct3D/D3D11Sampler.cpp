#include "D3D11Sampler.h"
#include "D3D11Utils.h"
#include "D3D11Check.h"

namespace Viscos {

	D3D11Sampler::D3D11Sampler(D3D11Graphics& graphics, const Description& desc)
		:
		Sampler(desc), m_Graphics(graphics)
	{
		D3D11_SAMPLER_DESC sd{};
		sd.Filter = Utils::TranslateFilter(desc.MinFilter, desc.MagFilter, desc.MipFilter);
		sd.AddressU = Utils::TranslateTextureAddressMode(desc.AddressU);
		sd.AddressV = Utils::TranslateTextureAddressMode(desc.AddressV);
		sd.AddressW = Utils::TranslateTextureAddressMode(desc.AddressW);
		sd.MipLODBias = 0.0f;
		sd.MaxAnisotropy = 1u;
		sd.ComparisonFunc = D3D11_COMPARISON_NEVER;
		sd.MinLOD = 0.0f;
		sd.MaxLOD = D3D11_FLOAT32_MAX;
		std::copy_n(desc.BorderColor, 4, sd.BorderColor);

		VISCOS_D3D11_CHECK_GFX(m_Graphics.GetDevice()->CreateSamplerState(&sd, m_SamplerState.GetAddressOf()), m_Graphics);
	}

	void D3D11Sampler::Bind(Shader::Stage stage, uint32_t slot)
	{
		VISCOS_ASSERT(slot < D3D11_COMMONSHADER_SAMPLER_SLOT_COUNT, "Invalid sampler slot!");

		using Stage = Shader::Stage;

		switch (stage)
		{
		case Stage::Vertex:
			m_Graphics.GetContext()->VSSetSamplers(slot, 1, m_SamplerState.GetAddressOf());
			break;
		case Stage::Pixel:
			m_Graphics.GetContext()->PSSetSamplers(slot, 1, m_SamplerState.GetAddressOf());
			break;
		default:
			VISCOS_ASSERT(false, "Invalid shader stage!");
			break;
		}
	}

}
