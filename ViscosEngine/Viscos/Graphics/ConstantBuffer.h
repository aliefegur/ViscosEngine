#pragma once

#include "Buffer.h"
#include "Shader.h"

#include <memory>

namespace Viscos {
	
	class VISCOS_API ConstantBuffer : public Buffer
	{
	public:
		~ConstantBuffer() override = default;

		virtual void Bind(Shader::Stage stage, uint32_t slot) = 0;

		static std::unique_ptr<ConstantBuffer> Create(Graphics& graphics, size_t size, Usage usage, const void* data = nullptr);

	protected:
		explicit ConstantBuffer(Usage usage) : Buffer(usage) {}
	};

}
