#pragma once

#include "Viscos/Core/API.h"
#include "Shader.h"

namespace Viscos {

#pragma region Base Class

	class VISCOS_API Texture
	{
	public:
		enum class Usage
		{
			Default,
			Static,
			Dynamic
		};

		enum class Format
		{
			R8_UNorm,
			RG8_UNorm,
			RGBA8_UNorm,

			R32_Float,
			RG32_Float,
			RGBA32_Float
		};

		static constexpr size_t GetBytesPerTexel(Format format) noexcept
		{
			switch (format)
			{
			case Format::R8_UNorm:		return 1;
			case Format::RG8_UNorm:		return 2;
			case Format::RGBA8_UNorm:	return 4;
			case Format::R32_Float:		return 4;
			case Format::RG32_Float:		return 8;
			case Format::RGBA32_Float:	return 16;
			}

			return 0;
		}

	public:
		virtual ~Texture() = default;

		Texture(const Texture&) = delete;
		Texture& operator=(const Texture&) = delete;

		virtual void Bind(Shader::Stage stage, uint32_t slot) = 0;

		Format GetFormat() const noexcept { return m_Format; }
		Usage GetUsage() const noexcept { return m_Usage; }

	protected:
		Texture(Format format, Usage usage) noexcept : m_Format(format), m_Usage(usage) { }

	private:
		Format	m_Format;
		Usage	m_Usage;
	};

#pragma endregion

#pragma region Texture 2D

	class VISCOS_API Texture2D : public Texture
	{
	public:
		~Texture2D() override = default;

		virtual void SetData(const void* data, size_t size) = 0;

		uint32_t GetWidth() const noexcept { return m_Width; }
		uint32_t GetHeight() const noexcept { return m_Height; }

		static std::unique_ptr<Texture2D> Create(Graphics& graphics, uint32_t width, uint32_t height, Format format, Usage usage, const void* data, size_t size);

	protected:
		Texture2D(uint32_t width, uint32_t height, Format format, Usage usage) noexcept : Texture(format, usage), m_Width(width), m_Height(height) { }

	private:
		uint32_t m_Width, m_Height;
	};

#pragma endregion

}
