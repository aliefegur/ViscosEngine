#pragma once

#include "Viscos/Core/API.h"

namespace Viscos {

	struct VertexAttribute
	{
		enum class Type
		{
			Float32,
			Int32,
			UInt32,
			Int16,
			UInt16,
			Int8,
			UInt8
		};

		Type Type;
		uint32_t ComponentCount;
		size_t Offset;
		bool Normalized = false;
		uint32_t SemanticIndex = 0;
		uint32_t Location = 0;
		std::string SemanticName;
	};

	class VertexBufferLayout
	{
	public:
		VISCOS_API VertexBufferLayout(size_t stride, std::initializer_list<VertexAttribute> attributes);
		virtual ~VertexBufferLayout() = default;

		VISCOS_API size_t GetStride() const;
		VISCOS_API const std::vector<VertexAttribute>& GetAttributes() const;

	private:
		size_t m_Stride;
		std::vector<VertexAttribute> m_Attributes;
	};

}
