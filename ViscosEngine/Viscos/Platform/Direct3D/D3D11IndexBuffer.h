#pragma once

#include "Viscos/Graphics/IndexBuffer.h"
#include "D3D11Buffer.h"

namespace Viscos {

	class D3D11IndexBuffer : public IndexBuffer, private D3D11Buffer
	{
	public:
		D3D11IndexBuffer(D3D11Graphics& graphics, const void* data, size_t size, Usage u, Type t);
		~D3D11IndexBuffer() override = default;

		void Bind() override;
		void SetData(const void* data, size_t size, size_t offset) override;
	};

}
