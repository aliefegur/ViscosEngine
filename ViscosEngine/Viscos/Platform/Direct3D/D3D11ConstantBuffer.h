#pragma once

#include "D3D11Buffer.h"
#include "D3D11Graphics.h"
#include "Viscos/Graphics/ConstantBuffer.h"

namespace Viscos {

	class D3D11ConstantBuffer : public ConstantBuffer, public D3D11Buffer
	{
	public:
		D3D11ConstantBuffer(D3D11Graphics& graphics, size_t size, Usage usage, const void* data);
		
		void Bind(Shader::Stage stage, uint32_t slot) override;
		void SetData(const void* data, size_t size, size_t offset) override;
	};

}
