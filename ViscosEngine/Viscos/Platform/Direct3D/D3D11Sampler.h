#pragma once

#include "Viscos/Graphics/Sampler.h"
#include "D3D11Graphics.h"

namespace Viscos {

	class D3D11Sampler : public Sampler
	{
	public:
		D3D11Sampler(D3D11Graphics& graphics, const Description& desc);

		void Bind(Shader::Stage stage, uint32_t slot) override;

	private:
		D3D11Graphics& m_Graphics;
		
		Microsoft::WRL::ComPtr<ID3D11SamplerState> m_SamplerState;
	};

}
