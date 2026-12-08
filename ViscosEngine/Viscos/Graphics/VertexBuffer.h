#pragma once

#include "Viscos/Core/API.h"
#include "Buffer.h"

#include <memory>

namespace Viscos {

	class VISCOS_API VertexBuffer : public Buffer
	{
	public:
		using Buffer::Buffer;

		virtual ~VertexBuffer() = default;

		virtual void Bind(uint32_t stride, uint32_t slot, uint32_t offset) = 0;

		static std::unique_ptr<VertexBuffer> Create(Graphics& graphics, const void* data, size_t size, Usage u);
	};

}
