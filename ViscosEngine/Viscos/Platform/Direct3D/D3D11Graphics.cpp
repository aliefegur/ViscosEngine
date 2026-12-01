#include "D3D11Graphics.h"

#include "D3D11Exception.h"
#include "D3D11Check.h"

namespace Viscos {

	D3D11Graphics::D3D11Graphics(NativeHandle nativeWindow) : Graphics(nativeWindow)
	{
		HWND hWnd = static_cast<HWND>(nativeWindow);

		if (!hWnd || !IsWindow(hWnd))
			throw ViscosException("Invalid Win32 window handle!");

		CreateDevice();
		m_Diagnostics.Attach(m_Device.Get());
		CreateSwapChain(hWnd);
		CreateRenderTargetView();
	}

	void D3D11Graphics::Present()
	{
		// TODO: Remove this clear section
		const float color[] = { 1.0f, 1.0f, 0.0f, 1.0f };
		m_Context->ClearRenderTargetView(m_RTV.Get(), color);

		// TODO: VSync check m_SwapChain->Present(vsync ? 1u : 0u, 0u);
		// Currently VSync locked ON
		VISCOS_D3D11_CHECK(m_SwapChain->Present(1u, 0u));
	}

	void D3D11Graphics::CreateDevice()
	{
		UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;

#ifdef _DEBUG
		flags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

		constexpr D3D_FEATURE_LEVEL featureLevels[] = {
			D3D_FEATURE_LEVEL_11_0
		};

		HRESULT hr = D3D11CreateDevice(
			nullptr,
			D3D_DRIVER_TYPE_HARDWARE,
			nullptr,
			flags,
			featureLevels,
			static_cast<UINT>(std::size(featureLevels)),
			D3D11_SDK_VERSION,
			m_Device.ReleaseAndGetAddressOf(),
			&m_FeatureLevel,
			m_Context.ReleaseAndGetAddressOf()
		);

		if (FAILED(hr))
		{
			throw D3D11Exception(hr, "D3D11CreateDevice");
		}
	}

	void D3D11Graphics::CreateSwapChain(HWND hWnd)
	{
		Microsoft::WRL::ComPtr<IDXGIDevice> dxgiDevice;
		VISCOS_D3D11_CHECK(m_Device.As(&dxgiDevice));

		Microsoft::WRL::ComPtr<IDXGIAdapter> adapter;
		VISCOS_D3D11_CHECK(
			dxgiDevice->GetAdapter(adapter.GetAddressOf())
		);

		Microsoft::WRL::ComPtr<IDXGIFactory2> factory;
		VISCOS_D3D11_CHECK(
			adapter->GetParent(
				IID_PPV_ARGS(factory.GetAddressOf())
			)
		);

		DXGI_SWAP_CHAIN_DESC desc{};
		desc.SampleDesc.Count = 1;	// TODO: Use this for anti-aliasing in future
		desc.SampleDesc.Quality = 0;
		desc.BufferDesc.Width = 0;
		desc.BufferDesc.Height = 0;
		desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		desc.BufferCount = 2;
		desc.OutputWindow = hWnd;
		desc.Windowed = TRUE;
		desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

		VISCOS_D3D11_CHECK(factory->CreateSwapChain(
			m_Device.Get(),
			&desc,
			m_SwapChain.GetAddressOf()
		));

		VISCOS_D3D11_CHECK(
			factory->MakeWindowAssociation(
				hWnd,
				DXGI_MWA_NO_ALT_ENTER
			)
		);
	}

	void D3D11Graphics::CreateRenderTargetView()
	{
		Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;

		VISCOS_D3D11_CHECK(
			m_SwapChain->GetBuffer(
				0,
				IID_PPV_ARGS(backBuffer.GetAddressOf())
			)
		);

		VISCOS_D3D11_CHECK(
			m_Device->CreateRenderTargetView(
				backBuffer.Get(),
				nullptr,
				m_RTV.GetAddressOf()
			)
		);

		m_Context->OMSetRenderTargets(1, m_RTV.GetAddressOf(), nullptr);
	}

}
