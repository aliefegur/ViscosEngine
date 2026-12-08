#pragma once

#include "Viscos/Graphics/VertexBuffer.h"
#include "D3D11Buffer.h"

namespace Viscos {

	class D3D11VertexBuffer : public VertexBuffer, private D3D11Buffer
	{
	public:
		D3D11VertexBuffer(D3D11Graphics& graphics, const void* data, size_t size, Usage u);
		~D3D11VertexBuffer() override = default;

		void Bind(uint32_t stride, uint32_t slot, uint32_t offset) override;

		void SetData(const void* data, size_t size, size_t offset) override;
	};

}
