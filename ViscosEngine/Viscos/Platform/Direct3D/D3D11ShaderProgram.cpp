#include "D3D11ShaderProgram.h"

#include "Viscos/Core/Log.h"
#include "Viscos/Core/Assert.h"

namespace Viscos {

	D3D11ShaderProgram::D3D11ShaderProgram(D3D11Graphics& graphics)
		:
		m_Graphics(graphics)
	{
	}

	void D3D11ShaderProgram::Attach(const std::shared_ptr<Shader>& shader)
	{
		if (m_Linked)
		{
			VSCS_CORE_WARN("Cannot attach a shared after linking!");
			return;
		}

		auto d3dshader = std::dynamic_pointer_cast<D3D11Shader>(shader);

		if (!d3dshader)
		{
			VSCS_CORE_ERROR("Expected a valid D3D11 shader.");
			return;
		}

		if (&d3dshader->GetGraphics() != &m_Graphics)
		{
			VSCS_CORE_ERROR("Shader belongs to a different graphics instance.");
			return;
		}

		switch (d3dshader->GetStage())
		{
		case Shader::Stage::Vertex:
			if (m_VertexShader)
			{
				VSCS_CORE_WARN("A vertex shader is already attached!");
				return;
			}
			m_VertexShader = std::dynamic_pointer_cast<D3D11VertexShader>(d3dshader);

			if (!m_VertexShader) VSCS_CORE_ERROR("Invalid D3D11 vertex shader.");

			break;

		case Shader::Stage::Pixel:
			if (m_PixelShader)
			{
				VSCS_CORE_WARN("A pixel shader is already attached!");
				return;
			}
			m_PixelShader = std::dynamic_pointer_cast<D3D11PixelShader>(d3dshader);

			if (!m_PixelShader) VSCS_CORE_ERROR("Invalid D3D11 pixel shader.");

			break;

		default:
			VSCS_CORE_ERROR("Unsupported shader stage.");
			break;
		}
	}

	void D3D11ShaderProgram::Link()
	{
		if (m_Linked)
		{
			VSCS_CORE_WARN("Shader program already linked!");
			return;
		}

		if (!m_VertexShader || !m_PixelShader)
		{
			VSCS_CORE_ERROR("Linking requires a vertex shader and a pixel shader!");
			return;
		}

		m_Linked = true;
	}

	void D3D11ShaderProgram::Bind() const
	{
		if (!m_Linked)
		{
			VSCS_CORE_ERROR("Link the shader program before binding it.");
			return;
		}

		auto* context = m_Graphics.GetContext();

		context->VSSetShader(m_VertexShader->Get(), nullptr, 0);
		context->PSSetShader(m_PixelShader->Get(), nullptr, 0);
	}

	const D3D11VertexShader* D3D11ShaderProgram::GetVertexStage() const noexcept
	{
		return m_VertexShader.get();
	}

}
