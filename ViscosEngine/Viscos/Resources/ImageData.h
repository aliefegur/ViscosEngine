#pragma once

namespace Viscos {

	struct ImageData
	{
		uint32_t Width = 0;
		uint32_t Height = 0;

		std::vector<uint8_t> Pixels;
	};

}
