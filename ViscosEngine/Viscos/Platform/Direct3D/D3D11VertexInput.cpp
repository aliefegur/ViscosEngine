#include "D3D11VertexInput.h"
#include "D3D11Shader.h"
#include "D3D11Check.h"
#include "D3D11Exception.h"

#include "Viscos/Core/Assert.h"

namespace Viscos {

	D3D11VertexInput::D3D11VertexInput(D3D11Graphics& graphics)
		:
		m_Graphics(graphics)
	{
	}

	void D3D11VertexInput::AddVertexBuffer(VertexBuffer& buffer, VertexBufferLayout& layout)
	{
		m_VertexBuffers.push_back({ &buffer, layout });
		m_InputLayout.Reset();
	}

	void D3D11VertexInput::Build(const Shader& vertexShader)
	{
		const auto* shader = dynamic_cast<const D3D11VertexShader*>(&vertexShader);

		VISCOS_ASSERT(shader != nullptr, "Invalid D3D11 vertex shader!");

		auto* bytecode = shader->GetBytecode();

		std::vector<D3D11_INPUT_ELEMENT_DESC> elements;

		for (uint32_t slot = 0; slot < m_VertexBuffers.size(); ++slot)
		{
			const auto& binding = m_VertexBuffers[slot];

			for (const auto& attrib : binding.Layout.GetAttributes())
			{
				D3D11_INPUT_ELEMENT_DESC desc{};

				desc.SemanticName = attrib.SemanticName.c_str();
				desc.SemanticIndex = attrib.SemanticIndex;
				desc.Format = TranslateFormat(attrib);
				desc.InputSlot = slot;
				desc.AlignedByteOffset = static_cast<UINT>(attrib.Offset);
				desc.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
				desc.InstanceDataStepRate = 0;

				elements.push_back(desc);
			}
		}

		Microsoft::WRL::ComPtr<ID3D11InputLayout> inputLayout;

		VISCOS_D3D11_CHECK_GFX(
			m_Graphics.GetDevice()->CreateInputLayout(
				elements.data(),
				static_cast<UINT>(elements.size()),
				bytecode->GetBufferPointer(),
				bytecode->GetBufferSize(),
				inputLayout.GetAddressOf()
			),
			m_Graphics
		);

		m_InputLayout = std::move(inputLayout);
	}

	void D3D11VertexInput::Bind()
	{
		VISCOS_ASSERT(m_InputLayout.Get() != nullptr, "Vertex Input has not been built!");

		m_Graphics.GetContext()->IASetInputLayout(m_InputLayout.Get());

		for (uint32_t slot = 0; slot < m_VertexBuffers.size(); ++slot)
		{
			const auto& binding = m_VertexBuffers[slot];

			binding.Buffer->Bind(
				static_cast<uint32_t>(binding.Layout.GetStride()),
				slot,
				0
			);
		}

		if (m_IndexBuffer)
		{
			m_IndexBuffer->Bind();
		}
		else
		{
			m_Graphics.GetContext()->IASetIndexBuffer(nullptr, DXGI_FORMAT_R16_UINT, 0);
		}
	}

    DXGI_FORMAT D3D11VertexInput::TranslateFormat(const VertexAttribute& attribute)
    {
        const bool normalized = attribute.Normalized;

        switch (attribute.Type)
        {
        case VertexAttribute::Type::Float32:
            switch (attribute.ComponentCount)
            {
            case 1: return DXGI_FORMAT_R32_FLOAT;
            case 2: return DXGI_FORMAT_R32G32_FLOAT;
            case 3: return DXGI_FORMAT_R32G32B32_FLOAT;
            case 4: return DXGI_FORMAT_R32G32B32A32_FLOAT;
            }
            break;

        case VertexAttribute::Type::UInt32:
            if (normalized)
                break;

            switch (attribute.ComponentCount)
            {
            case 1: return DXGI_FORMAT_R32_UINT;
            case 2: return DXGI_FORMAT_R32G32_UINT;
            case 3: return DXGI_FORMAT_R32G32B32_UINT;
            case 4: return DXGI_FORMAT_R32G32B32A32_UINT;
            }
            break;

        case VertexAttribute::Type::UInt16:
            switch (attribute.ComponentCount)
            {
            case 1: return normalized
                ? DXGI_FORMAT_R16_UNORM
                : DXGI_FORMAT_R16_UINT;

            case 2: return normalized
                ? DXGI_FORMAT_R16G16_UNORM
                : DXGI_FORMAT_R16G16_UINT;

            case 4: return normalized
                ? DXGI_FORMAT_R16G16B16A16_UNORM
                : DXGI_FORMAT_R16G16B16A16_UINT;
            }
            break;

        case VertexAttribute::Type::UInt8:
            switch (attribute.ComponentCount)
            {
            case 1: return normalized
                ? DXGI_FORMAT_R8_UNORM
                : DXGI_FORMAT_R8_UINT;

            case 2: return normalized
                ? DXGI_FORMAT_R8G8_UNORM
                : DXGI_FORMAT_R8G8_UINT;

            case 4: return normalized
                ? DXGI_FORMAT_R8G8B8A8_UNORM
                : DXGI_FORMAT_R8G8B8A8_UINT;
            }
            break;

        case VertexAttribute::Type::Int32:
            if (normalized)
                break;

            switch (attribute.ComponentCount)
            {
            case 1: return DXGI_FORMAT_R32_SINT;
            case 2: return DXGI_FORMAT_R32G32_SINT;
            case 3: return DXGI_FORMAT_R32G32B32_SINT;
            case 4: return DXGI_FORMAT_R32G32B32A32_SINT;
            }
            break;

        case VertexAttribute::Type::Int16:
            switch (attribute.ComponentCount)
            {
            case 1: return normalized
                ? DXGI_FORMAT_R16_SNORM
                : DXGI_FORMAT_R16_SINT;

            case 2: return normalized
                ? DXGI_FORMAT_R16G16_SNORM
                : DXGI_FORMAT_R16G16_SINT;

            case 4: return normalized
                ? DXGI_FORMAT_R16G16B16A16_SNORM
                : DXGI_FORMAT_R16G16B16A16_SINT;
            }
            break;

        case VertexAttribute::Type::Int8:
            switch (attribute.ComponentCount)
            {
            case 1: return normalized
                ? DXGI_FORMAT_R8_SNORM
                : DXGI_FORMAT_R8_SINT;

            case 2: return normalized
                ? DXGI_FORMAT_R8G8_SNORM
                : DXGI_FORMAT_R8G8_SINT;

            case 4: return normalized
                ? DXGI_FORMAT_R8G8B8A8_SNORM
                : DXGI_FORMAT_R8G8B8A8_SINT;
            }
            break;
        }

        // TODO: We can create graphics exception.
        throw ViscosException("Unsupported vertex attribute format");
    }

}
