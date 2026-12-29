#pragma once

#ifdef VISCOS_PLATFORM_WINDOWS
#include <Windows.h>

#include <d3d11_1.h>
#include <dxgi1_2.h>
#include <d3dcompiler.h>
#include <wrl/client.h>

#ifndef NDEBUG
#include <d3d11sdklayers.h>
#endif
#endif

#include <bitset>
#include <queue>
#include <vector>
#include <string>
#include <iostream>
#include <ostream>
#include <sstream>
#include <algorithm>
#include <functional>
#include <memory>
#include <cstdio>
#include <cstdlib>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <cassert>
#include <ctime>
#include <chrono>
#include <thread>
#include <limits>
#include <exception>
#include <source_location>
#include <string_view>
#include <format>

// Math headers
#include <Viscos/Math/Vector.h>
#include <Viscos/Math/Matrix.h>
#include <Viscos/Math/Transformations.h>
