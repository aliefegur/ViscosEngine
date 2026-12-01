#pragma once

#include <d3d11.h>
#include <wrl/client.h>

#include <cstdint>
#include <string>

#ifndef NDEBUG
#include <d3d11sdklayers.h>
#endif

namespace Viscos {

	class D3D11Diagnostics
	{
	public:
		void Attach(ID3D11Device* device);

		uint64_t Mark() const noexcept;
		std::string CollectSince(uint64_t mark) const;

	private:
#ifndef NDEBUG
		Microsoft::WRL::ComPtr<ID3D11InfoQueue> m_InfoQueue;
#endif
	};

}
