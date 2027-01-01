#pragma once

#include "Viscos/Core/API.h"
#include "Shader.h"

namespace Viscos {

	class VISCOS_API Sampler
	{
	public:
		enum class Filter
		{
			Point,
			Linear
		};

		enum class AddressMode
		{
			Repeat,
			MirroredRepeat,
			ClampToEdge,
			ClampToBorder
		};

		struct Description
		{
			Filter MinFilter = Filter::Linear;
			Filter MagFilter = Filter::Linear;
			Filter MipFilter = Filter::Linear;

			AddressMode AddressU = AddressMode::Repeat;
			AddressMode AddressV = AddressMode::Repeat;
			AddressMode AddressW = AddressMode::Repeat;

			float BorderColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
		};

		virtual ~Sampler() = default;

		Sampler(const Sampler&) = delete;
		Sampler& operator=(const Sampler&) = delete;

		virtual void Bind(Shader::Stage stage, uint32_t slot) = 0;

		const Description& GetDescription() const noexcept
		{
			return m_Description;
		}

		static std::unique_ptr<Sampler>	Create(Graphics& graphics, const Description& desc);

	protected:
		explicit Sampler(const Description& desc) noexcept : m_Description(desc) { }

	private:
		Description m_Description;
	};

}
