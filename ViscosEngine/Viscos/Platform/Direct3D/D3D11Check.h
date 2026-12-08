#pragma once

#include "D3D11Exception.h"
#include "D3D11Diagnostics.h"

#include <source_location>
#include <string_view>
#include <utility>

namespace Viscos::D3D11 {

	template<typename T>
	HRESULT Check(
		T&& operation,
		std::string_view name,
		D3D11Diagnostics* diagnostics = nullptr,
		ID3D11Device* device = nullptr,
		std::source_location location = std::source_location::current()
	)
	{
		const auto mark = diagnostics ? diagnostics->Mark() : 0;
		const HRESULT hr = std::forward<T>(operation)();
		
		if (SUCCEEDED(hr)) return hr;
		
		std::string messages;

		if (diagnostics)
			messages = diagnostics->CollectSince(mark);

		if (device && (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET))
		{
			throw D3D11DeviceRemovedException(
				hr,
				device->GetDeviceRemovedReason(),
				std::string(name),
				std::move(messages),
				location
			);
		}

		throw D3D11Exception(hr, std::string(name), std::move(messages), location);
	}

}

#define VISCOS_D3D11_CHECK_IMPL(call, name, diagnostics, device) \
    ::Viscos::D3D11::Check( \
        [&]() -> HRESULT { return (call); }, \
        name, \
        diagnostics, \
        device, \
        std::source_location::current() \
    )

#define VISCOS_D3D11_CHECK_EX(call, diagnostics, device) \
    VISCOS_D3D11_CHECK_IMPL( \
        call, #call, diagnostics, device \
    )

#define VISCOS_D3D11_CHECK(call) \
    VISCOS_D3D11_CHECK_IMPL( \
        call, #call, &m_Diagnostics, m_Device.Get() \
    )

#define VISCOS_D3D11_CHECK_GFX(call, gfx) \
	VISCOS_D3D11_CHECK_EX(call, &(gfx).GetDiagnostics(), (gfx).GetDevice())
