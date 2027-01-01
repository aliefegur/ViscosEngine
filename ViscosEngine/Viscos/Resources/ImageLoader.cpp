#include "ImageLoader.h"
#include "Viscos/Core/Exception.h"

#include <stb_image.h>

namespace Viscos {

	ImageData ImageLoader::Load(const std::filesystem::path& path)
	{
		int width, height, channels;

		std::unique_ptr<stbi_uc, decltype(&stbi_image_free)> pixels(
			stbi_load(path.string().c_str(), &width, &height, &channels, STBI_rgb_alpha),
			&stbi_image_free
		);

		if (!pixels)
		{
			// TODO: Resource not found exception
			throw ViscosException("Failed to laod image: " + path.string());
		}

		ImageData image;
		image.Width = static_cast<uint32_t>(width);
		image.Height = static_cast<uint32_t>(height);

		const size_t size = image.Width * image.Height * 4;

		image.Pixels.assign(pixels.get(), pixels.get() + size);

		return image;
	}

}
