#include "D3D11IndexBuffer.h"

#include "Viscos/Core/Assert.h"

namespace Viscos {

	static DXGI_FORMAT TranslateType(IndexBuffer::Type t)
	{
		switch (t)
		{
		case IndexBuffer::Type::Uint32:
			return DXGI_FORMAT_R32_UINT;
		case IndexBuffer::Type::Uint16:
			return DXGI_FORMAT_R16_UINT;
		default:
			VISCOS_ASSERT(false, "Unsupported index buffer type!");
			return DXGI_FORMAT_UNKNOWN;
		}
	}

	D3D11IndexBuffer::D3D11IndexBuffer(D3D11Graphics& graphics, const void* data, size_t size, Usage u, Type t)
		:
		IndexBuffer(u, t),
		D3D11Buffer(graphics, data, size, u, D3D11_BIND_INDEX_BUFFER)
	{
		const size_t indexSize = GetIndexSize();

		VISCOS_ASSERT(indexSize != 0, "Invalid index type!");
		VISCOS_ASSERT(size % indexSize == 0, "Invalid index buffer size alignment");

		m_Size = size;
		m_Count = size / indexSize;
	}

	void D3D11IndexBuffer::Bind()
	{
		m_Graphics.GetContext()->IASetIndexBuffer(m_Buffer.Get(), TranslateType(m_Type), 0);
	}

	void D3D11IndexBuffer::SetData(const void* data, size_t size, size_t offset)
	{
		const size_t indexSize = GetIndexSize();

		VISCOS_ASSERT(offset % indexSize == 0, "Invalid buffer offset alignment!");
		VISCOS_ASSERT(size % indexSize == 0, "Invalid buffer size alignment!");

		UpdateData(data, size, offset, m_Size, m_Usage);
	}

}
