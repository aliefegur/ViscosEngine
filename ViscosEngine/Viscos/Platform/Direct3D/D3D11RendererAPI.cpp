#include "D3D11RendererAPI.h"
#include "Viscos/Core/Assert.h"
#include "Viscos/Core/Exception.h"

namespace Viscos {

	D3D11RendererAPI::D3D11RendererAPI(Graphics& graphics)
		:
		m_Graphics(static_cast<D3D11Graphics&>(graphics))
	{
	}

	void D3D11RendererAPI::Clear(float r, float g, float b, float a)
	{
		const float color[] = { r, g, b, a };
		m_Graphics.GetContext()->ClearRenderTargetView(m_Graphics.GetRTV(), color);
	}

	void D3D11RendererAPI::SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height)
	{
		D3D11_VIEWPORT viewport = {};
		viewport.TopLeftX = static_cast<FLOAT>(x);
		viewport.TopLeftY = static_cast<FLOAT>(y);
		viewport.Width = static_cast<FLOAT>(width);
		viewport.Height = static_cast<FLOAT>(height);
		viewport.MinDepth = 0.0f;
		viewport.MaxDepth = 1.0f;

		m_Graphics.GetContext()->RSSetViewports(1, &viewport);
	}

	void D3D11RendererAPI::DrawIndexed(const VertexInput& input)
	{
		const auto& indexBuffer = input.GetIndexBuffer();
		const auto count = indexBuffer.GetCount();

		auto context = m_Graphics.GetContext();
		auto rtv = m_Graphics.GetRTV();
		
		context->OMSetRenderTargets(1, &rtv, nullptr); // TODO: Depth-stencil view
		context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST); // TODO: Implement a primitive topology abstraction
		context->DrawIndexed(static_cast<UINT>(count), 0u, 0);
	}

}
