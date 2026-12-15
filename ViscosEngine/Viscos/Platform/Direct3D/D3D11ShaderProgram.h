#pragma once

#include "Viscos/Graphics/ShaderProgram.h"
#include "D3D11Graphics.h"
#include "D3D11Shader.h"

namespace Viscos {

	class D3D11ShaderProgram : public ShaderProgram
	{
	public:
		explicit D3D11ShaderProgram(D3D11Graphics& graphics);
		~D3D11ShaderProgram() override = default;

		void Attach(const std::shared_ptr<Shader>& shader) override;
		void Link() override;

		void Bind() const override;

		const D3D11VertexShader* GetVertexStage() const noexcept;

	private:
		D3D11Graphics& m_Graphics;

		std::shared_ptr<D3D11VertexShader> m_VertexShader;
		std::shared_ptr<D3D11PixelShader> m_PixelShader;

		bool m_Linked = false;
	};

}
