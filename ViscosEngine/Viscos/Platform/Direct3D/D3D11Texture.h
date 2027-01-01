#pragma once

#include "Viscos/Graphics/Texture.h"
#include "D3D11Graphics.h"

namespace Viscos {

	class D3D11Texture2D : public Texture2D
	{
	public:
		D3D11Texture2D(D3D11Graphics& graphics, uint32_t width, uint32_t height, Format format, Usage usage, const void* data, size_t size);
		~D3D11Texture2D() override = default;

		void Bind(Shader::Stage stage, uint32_t slot) override;
		void SetData(const void* data, size_t size) override;

	private:
		D3D11Graphics& m_Graphics;

		Microsoft::WRL::ComPtr<ID3D11Texture2D> m_Texture;
		Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_SRV;
	};

}
