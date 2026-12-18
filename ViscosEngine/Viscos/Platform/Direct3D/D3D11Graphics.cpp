#include "D3D11Graphics.h"

#include "D3D11Exception.h"
#include "D3D11Check.h"

namespace Viscos {

	D3D11Graphics::D3D11Graphics(NativeHandle nativeWindow) : Graphics(nativeWindow)
	{
		HWND hWnd = static_cast<HWND>(nativeWindow);

		if (!hWnd || !IsWindow(hWnd)) throw ViscosException("Invalid Win32 window handle!");

		CreateDevice();
		CreateSwapChain(hWnd);
		CreateRenderTargetView();

		s_TargetAPI = GraphicsAPI::D3D11;
	}

	void D3D11Graphics::Present()
	{
		// TODO: VSync check m_SwapChain->Present(vsync ? 1u : 0u, 0u);
		// Currently VSync locked ON
		VISCOS_D3D11_CHECK(m_SwapChain->Present(1u, 0u));
		m_Context->OMSetRenderTargets(1u, m_RTV.GetAddressOf(), nullptr); // TODO: Depth-stencil view
	}

	void D3D11Graphics::Resize(uint32_t width, uint32_t height)
	{
		if (width == 0 || height == 0) return;

		// Unbind render targets
		m_Context->OMSetRenderTargets(0, nullptr, nullptr);

		// release the existing render target view
		m_RTV.Reset();

		// Resize swap chain buffers
		VISCOS_D3D11_CHECK(m_SwapChain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0));

		// Recreate the render target view
		CreateRenderTargetView();
	}

	void D3D11Graphics::CreateDevice()
	{
		Microsoft::WRL::ComPtr<ID3D11Device> baseDevice;
		Microsoft::WRL::ComPtr<ID3D11DeviceContext> baseContext;

		UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;

#ifdef _DEBUG
		flags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

		constexpr D3D_FEATURE_LEVEL featureLevels[] = { D3D_FEATURE_LEVEL_11_0 };

		HRESULT hr = D3D11CreateDevice(
			nullptr,
			D3D_DRIVER_TYPE_HARDWARE,
			nullptr,
			flags,
			featureLevels,
			std::size(featureLevels),
			D3D11_SDK_VERSION,
			baseDevice.ReleaseAndGetAddressOf(),
			&m_FeatureLevel,
			baseContext.ReleaseAndGetAddressOf()
		);

		if (FAILED(hr)) throw D3D11Exception(hr, "D3D11CreateDevice");

		VISCOS_D3D11_CHECK(baseDevice.As(&m_Device));
		VISCOS_D3D11_CHECK(baseContext.As(&m_Context));

		m_Diagnostics.Attach(m_Device.Get());
	}

	void D3D11Graphics::CreateSwapChain(HWND hWnd)
	{
		Microsoft::WRL::ComPtr<IDXGIDevice> dxgiDevice;
		VISCOS_D3D11_CHECK(m_Device.As(&dxgiDevice));

		Microsoft::WRL::ComPtr<IDXGIAdapter> adapter;
		VISCOS_D3D11_CHECK(dxgiDevice->GetAdapter(adapter.GetAddressOf()));

		Microsoft::WRL::ComPtr<IDXGIFactory2> factory;
		VISCOS_D3D11_CHECK(adapter->GetParent(IID_PPV_ARGS(factory.GetAddressOf())));

		DXGI_SWAP_CHAIN_DESC1 desc{};
		desc.SampleDesc.Count = 1;
		desc.SampleDesc.Quality = 0;
		desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		desc.BufferCount = 2;
		desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
		desc.Scaling = DXGI_SCALING_STRETCH;
		desc.AlphaMode = DXGI_ALPHA_MODE_IGNORE;

		VISCOS_D3D11_CHECK(factory->CreateSwapChainForHwnd(
			m_Device.Get(),
			hWnd,
			&desc,
			nullptr,
			nullptr,
			m_SwapChain.ReleaseAndGetAddressOf()
		));

		VISCOS_D3D11_CHECK(factory->MakeWindowAssociation(hWnd, DXGI_MWA_NO_ALT_ENTER));
	}

	void D3D11Graphics::CreateRenderTargetView()
	{
		Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;

		VISCOS_D3D11_CHECK(m_SwapChain->GetBuffer(0, IID_PPV_ARGS(backBuffer.GetAddressOf())));
		VISCOS_D3D11_CHECK(m_Device->CreateRenderTargetView(backBuffer.Get(), nullptr, m_RTV.GetAddressOf()));

		m_Context->OMSetRenderTargets(1, m_RTV.GetAddressOf(), nullptr);
	}

}
