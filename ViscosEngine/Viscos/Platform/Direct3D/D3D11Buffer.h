#pragma once

#include <d3d11_1.h>
#include <wrl/client.h>

#include "Viscos/Graphics/Buffer.h"
#include "D3D11Graphics.h"

namespace Viscos {

	class D3D11Buffer
	{
	protected:
		D3D11Buffer(D3D11Graphics& graphics, const void* data, size_t size, Buffer::Usage usage, UINT bindFlags);
		~D3D11Buffer() = default;

		void UpdateData(const void* data, size_t size, size_t offset, size_t capacity, Buffer::Usage usage);

		D3D11Graphics& m_Graphics;
		Microsoft::WRL::ComPtr<ID3D11Buffer> m_Buffer;

	private:
		D3D11Buffer(const D3D11Buffer&) = delete;
		D3D11Buffer& operator=(const D3D11Buffer&) = delete;
	};

}
