#include "D3D11Buffer.h"
#include "D3D11Check.h"
#include "Viscos/Core/Assert.h"

namespace Viscos {

	D3D11Buffer::D3D11Buffer(D3D11Graphics& graphics, const void* data, size_t size, UINT bindFlags)
		:
		m_Graphics(graphics)
	{
		VISCOS_ASSERT(size != 0 && size <= (std::numeric_limits<UINT>::max)(), "Invalid buffer size");

		D3D11_BUFFER_DESC bd = {};
		bd.ByteWidth = static_cast<UINT>(size);
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.BindFlags = bindFlags;
		bd.CPUAccessFlags = 0;
		bd.MiscFlags = 0;
		bd.StructureByteStride = 0;

		D3D11_SUBRESOURCE_DATA sd = {};
		sd.pSysMem = data;
		sd.SysMemPitch = 0;
		sd.SysMemSlicePitch = 0;

		VISCOS_D3D11_CHECK_GFX(
			m_Graphics.GetDevice()->CreateBuffer(
				&bd, 
				data ? &sd : nullptr, 
				m_Buffer.GetAddressOf()
			),
			m_Graphics
		);
	}

	void D3D11Buffer::UpdateData(const void* data, size_t size, size_t offset, size_t capacity)
	{
		VISCOS_ASSERT(offset <= capacity && size <= capacity - offset, "Write exceeds buffer capacity");
		
		if (size == 0) return;
		
		VISCOS_ASSERT(data != nullptr, "Buffer data cannot ve nullptr!");

		D3D11_BOX box{};
		box.left = static_cast<UINT>(offset);
		box.right = static_cast<UINT>(offset + size);
		box.top = 0;
		box.bottom = 1;
		box.front = 0;
		box.back = 1;

		m_Graphics.GetContext()->UpdateSubresource(m_Buffer.Get(), 0, &box, data, 0, 0);
	}

}
