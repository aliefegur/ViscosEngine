#include "D3D11Buffer.h"
#include "D3D11Check.h"
#include "D3D11Utils.h"
#include "Viscos/Core/Assert.h"

namespace Viscos {

	D3D11Buffer::D3D11Buffer(D3D11Graphics& graphics, const void* data, size_t size, Buffer::Usage usage, UINT bindFlags)
		:
		m_Graphics(graphics)
	{
		VISCOS_ASSERT(size != 0 && size <= (std::numeric_limits<UINT>::max)(), "Invalid buffer size");

		D3D11_BUFFER_DESC bd = {};
		bd.ByteWidth = static_cast<UINT>(size);
		bd.Usage = Utils::TranslateUsage(usage);
		bd.BindFlags = bindFlags;
		bd.CPUAccessFlags = Utils::TranslateCPUAccessFlags(usage);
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

	void D3D11Buffer::UpdateData(const void* data, size_t size, size_t offset, size_t capacity, Buffer::Usage usage)
	{
		VISCOS_ASSERT(usage != Buffer::Usage::Static, "Static buffers cannot be updated!");
		VISCOS_ASSERT(offset <= capacity && size <= capacity - offset, "Write exceeds buffer capacity");
		
		if (size == 0) return;
		
		VISCOS_ASSERT(data != nullptr, "Buffer data cannot be nullptr!");

		if (usage == Buffer::Usage::Default)
		{
			D3D11_BOX box{};
			box.left = static_cast<UINT>(offset);
			box.right = static_cast<UINT>(offset + size);
			box.top = 0;
			box.bottom = 1;
			box.front = 0;
			box.back = 1;

			const D3D11_BOX* dstBox = (offset == 0 && size == capacity) ? nullptr : &box;

			m_Graphics.GetContext()->UpdateSubresource(m_Buffer.Get(), 0, dstBox, data, 0, 0);
		}
		else if (usage == Buffer::Usage::Dynamic)
		{
			VISCOS_ASSERT(offset == 0, "Dynamic buffer updates must start at zero");

			auto context = m_Graphics.GetContext();

			D3D11_MAPPED_SUBRESOURCE mapped{};
			VISCOS_D3D11_CHECK_GFX(context->Map(m_Buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped), m_Graphics);
			std::memcpy(mapped.pData, data, size);
			context->Unmap(m_Buffer.Get(), 0);
		}
	}

}
