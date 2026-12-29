#include "D3D11ConstantBuffer.h"
#include "Viscos/Core/Assert.h"

namespace Viscos {

	static constexpr size_t ValidateConstantBufferSize(size_t size) noexcept
	{
		VISCOS_ASSERT(size != 0, "Constant buffer size cannot be zero!");
		VISCOS_ASSERT(size % 16 == 0, "Constant buffer size must be a multiple of 16!");
		VISCOS_ASSERT(size <= D3D11_REQ_CONSTANT_BUFFER_ELEMENT_COUNT * 16u, "Constant buffer size exceeds the maximum allowed size!");
		return size;
	}

	D3D11ConstantBuffer::D3D11ConstantBuffer(D3D11Graphics& graphics, size_t size, Usage usage, const void* data)
		:
		D3D11Buffer(graphics, data, ValidateConstantBufferSize(size), usage, D3D11_BIND_CONSTANT_BUFFER),
		ConstantBuffer(usage)
	{
		m_Size = size;
	}

	void D3D11ConstantBuffer::Bind(Shader::Stage stage, uint32_t slot)
	{
		VISCOS_ASSERT(slot < D3D11_COMMONSHADER_CONSTANT_BUFFER_API_SLOT_COUNT, "Invalid constant buffer slot!");

		auto context = m_Graphics.GetContext();

		switch (stage)
		{
		case Shader::Stage::Vertex:
			context->VSSetConstantBuffers(slot, 1, m_Buffer.GetAddressOf());
			break;
		case Shader::Stage::Pixel:
			context->PSSetConstantBuffers(slot, 1, m_Buffer.GetAddressOf());
			break;
		default:
			VISCOS_ASSERT(false, "Unsupported shader stage!");
			break;
		}
	}

	void D3D11ConstantBuffer::SetData(const void* data, size_t size, size_t offset)
	{
		VISCOS_ASSERT(offset == 0, "Constent buffer updates must start at zero!");
		VISCOS_ASSERT(size == m_Size, "Constant buffers must be updated entirely!");

		UpdateData(data, size, offset, m_Size, m_Usage);
	}

}
