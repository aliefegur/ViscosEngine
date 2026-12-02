#pragma once

#include "Viscos/Graphics/RendererAPI.h"
#include "D3D11Graphics.h"

namespace Viscos {

	class D3D11RendererAPI : public RendererAPI
	{
	public:
		D3D11RendererAPI(Graphics& graphics);
		~D3D11RendererAPI() = default;

		void Clear(float r, float g, float b, float a) override;
		void SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) override;
		void DrawIndexed(const VertexInput& input) override;

	private:
		D3D11Graphics& m_Graphics;
	};

}
