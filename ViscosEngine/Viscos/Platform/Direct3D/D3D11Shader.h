#pragma once

#include "Viscos/Graphics/Shader.h"
#include "D3D11Graphics.h"

namespace Viscos {

	class D3D11Shader : public Shader
	{
	public:
		D3D11Shader(D3D11Graphics& graphics, Stage stage, Microsoft::WRL::ComPtr<ID3DBlob> bytecode);
		~D3D11Shader() override = default;

		ID3D10Blob* GetBytecode() const noexcept;

		const D3D11Graphics& GetGraphics() const noexcept;

		static std::shared_ptr<D3D11Shader> CreateFromFile(D3D11Graphics& graphics, Stage stage, const std::filesystem::path& path);

	protected:
		D3D11Graphics& m_Graphics;
		Microsoft::WRL::ComPtr<ID3DBlob> m_Bytecode;
		Microsoft::WRL::ComPtr<ID3D11DeviceChild> m_Shader;
	};

	class D3D11VertexShader : public D3D11Shader
	{
	public:
		D3D11VertexShader(D3D11Graphics& graphics, Microsoft::WRL::ComPtr<ID3DBlob> bytecode);
		~D3D11VertexShader() override = default;

		ID3D11VertexShader* Get() const noexcept;

	private:
		Microsoft::WRL::ComPtr<ID3D11VertexShader> m_Shader;
	};

	class D3D11PixelShader : public D3D11Shader
	{
	public:
		D3D11PixelShader(D3D11Graphics& graphics, Microsoft::WRL::ComPtr<ID3DBlob> bytecode);
		~D3D11PixelShader() override = default;

		ID3D11PixelShader* Get() const noexcept;

	private:
		Microsoft::WRL::ComPtr<ID3D11PixelShader> m_Shader;
	};

}
