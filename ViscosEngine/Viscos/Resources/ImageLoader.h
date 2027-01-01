#pragma once

#include "Viscos/Core/API.h"
#include "ImageData.h"

#include <filesystem>

namespace Viscos {

	class VISCOS_API ImageLoader
	{
	public:
		static ImageData Load(const std::filesystem::path& path);
	};

}
