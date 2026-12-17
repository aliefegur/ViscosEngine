#pragma once

#include "Viscos/Graphics/Graphics.h"
#include "D3D11Diagnostics.h"

#include <d3d11.h>
#include <d3d11_1.h>
#include <dxgi.h>
#include <wrl/client.h>

namespace Viscos {

	class D3D11Graphics final : public Graphics
	{
	public:
		explicit D3D11Graphics(NativeHandle nativeWindow);
		~D3D11Graphics() override = default;

		void Present() override;

		void Resize(uint32_t width, uint32_t height) override;

		ID3D11Device* GetDevice() const noexcept { return m_Device.Get(); }
		ID3D11DeviceContext* GetContext() const noexcept { return m_Context.Get(); }
		ID3D11RenderTargetView* GetRTV() const noexcept { return m_RTV.Get(); }
		D3D11Diagnostics& GetDiagnostics() noexcept { return m_Diagnostics; }

	private:
		void CreateDevice();
		void CreateSwapChain(HWND hWnd);
		void CreateRenderTargetView();

	private:
		Microsoft::WRL::ComPtr<ID3D11Device1> m_Device;
		Microsoft::WRL::ComPtr<ID3D11DeviceContext1> m_Context;

		Microsoft::WRL::ComPtr<IDXGISwapChain1> m_SwapChain;
		Microsoft::WRL::ComPtr<ID3D11RenderTargetView> m_RTV;

		D3D11Diagnostics m_Diagnostics;
		D3D_FEATURE_LEVEL m_FeatureLevel{};
	};

}
