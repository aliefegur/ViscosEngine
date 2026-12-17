#pragma once

#include "Viscos/Graphics/VertexInput.h"
#include "D3D11Graphics.h"

namespace Viscos {

	class D3D11VertexInput : public VertexInput
	{
	public:
		D3D11VertexInput(D3D11Graphics& graphics);
		~D3D11VertexInput() override = default;

		void AddVertexBuffer(VertexBuffer& buffer, VertexBufferLayout& layout) override;

		void Build(const Shader& vertexShader) override;

		void Bind() override;

	private:
		struct VertexBufferBinding
		{
			VertexBuffer* Buffer;
			VertexBufferLayout Layout;
		};

		D3D11Graphics& m_Graphics;

		Microsoft::WRL::ComPtr<ID3D11InputLayout> m_InputLayout;

		std::vector<VertexBufferBinding> m_VertexBuffers;

		static DXGI_FORMAT TranslateFormat(const VertexAttribute& attribute);
	};

}
