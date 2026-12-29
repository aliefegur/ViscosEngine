#include "D3D11VertexBuffer.h"
#include "Viscos/Core/Assert.h"

namespace Viscos {

	D3D11VertexBuffer::D3D11VertexBuffer(D3D11Graphics& graphics, const void* data, size_t size, Usage u)
		:
		VertexBuffer(u), D3D11Buffer(graphics, data, size, u, D3D11_BIND_VERTEX_BUFFER)
	{
		m_Size = size;
	}

	void D3D11VertexBuffer::Bind(uint32_t stride, uint32_t slot, uint32_t offset)
	{
		VISCOS_ASSERT(slot < D3D11_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT, "Invalid vertex buffer slot!");
		VISCOS_ASSERT(offset <= m_Size, "Invalid vertex buffer offset!");

		ID3D11Buffer* buffer = m_Buffer.Get();
		m_Graphics.GetContext()->IASetVertexBuffers(slot, 1, &buffer, &stride, &offset);
	}

	void D3D11VertexBuffer::SetData(const void* data, size_t size, size_t offset)
	{
		UpdateData(data, size, offset, m_Size, m_Usage);
	}

}
