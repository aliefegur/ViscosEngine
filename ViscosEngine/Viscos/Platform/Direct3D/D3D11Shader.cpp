#include "D3D11Shader.h"

#include "Viscos/Core/Assert.h"
#include "Viscos/Core/Log.h"
#include "D3D11Check.h"

namespace Viscos {

#pragma region D3D11 Shader Base
	
	D3D11Shader::D3D11Shader(D3D11Graphics& graphics, Stage stage, Microsoft::WRL::ComPtr<ID3DBlob> bytecode)
		:
		Shader(stage),
		m_Graphics(graphics),
		m_Bytecode(bytecode)
	{
		VISCOS_ASSERT(m_Bytecode && m_Bytecode->GetBufferSize() > 0, "Invalid shader bytecode!");
	}

	ID3D10Blob* D3D11Shader::GetBytecode() const noexcept
	{
		return m_Bytecode.Get();
	}

	const D3D11Graphics& D3D11Shader::GetGraphics() const noexcept
	{
		return m_Graphics;
	}

	std::shared_ptr<D3D11Shader> D3D11Shader::CreateFromFile(D3D11Graphics& graphics, Stage stage, const std::filesystem::path& path)
	{
		Microsoft::WRL::ComPtr<ID3DBlob> bytecode;
		
		VISCOS_D3D11_CHECK_GFX(
			D3DReadFileToBlob(path.c_str(), bytecode.GetAddressOf()),
			graphics
		);

		switch (stage)
		{
		case Stage::Vertex:
			return std::make_shared<D3D11VertexShader>(graphics, bytecode);
		case Stage::Pixel:
			return std::make_shared<D3D11PixelShader>(graphics, bytecode);
		default:
			VSCS_CORE_ERROR("Unsupported D3D11 shader stage!");
			return nullptr;
		}
	}

#pragma endregion

#pragma region D3D11 Vertex Shader

	D3D11VertexShader::D3D11VertexShader(D3D11Graphics& graphics, Microsoft::WRL::ComPtr<ID3DBlob> bytecode)
		:
		D3D11Shader(graphics, Stage::Vertex, std::move(bytecode))
	{
		VISCOS_D3D11_CHECK_GFX(
			m_Graphics.GetDevice()->CreateVertexShader(
				m_Bytecode->GetBufferPointer(), 
				m_Bytecode->GetBufferSize(), 
				nullptr, 
				m_Shader.GetAddressOf()
			),
			m_Graphics
		);
	}

	ID3D11VertexShader* D3D11VertexShader::Get() const noexcept
	{
		return m_Shader.Get();
	}

#pragma endregion

#pragma region D3D11 Pixel Shader

	D3D11PixelShader::D3D11PixelShader(D3D11Graphics& graphics, Microsoft::WRL::ComPtr<ID3DBlob> bytecode)
		:
		D3D11Shader(graphics, Stage::Pixel, std::move(bytecode))
	{
		VISCOS_D3D11_CHECK_GFX(
			m_Graphics.GetDevice()->CreatePixelShader(
				m_Bytecode->GetBufferPointer(),
				m_Bytecode->GetBufferSize(),
				nullptr,
				m_Shader.GetAddressOf()
			),
			m_Graphics
		);
	}

	ID3D11PixelShader* D3D11PixelShader::Get() const noexcept
	{
		return m_Shader.Get();
	}

#pragma endregion

}
