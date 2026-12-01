#include "D3D11Exception.h"

namespace Viscos {

	namespace {

		std::string DescribeHRESULT(HRESULT hr)
		{
			LPSTR rawBuffer = nullptr;

			const DWORD length = FormatMessageA(
				FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
				nullptr,
				static_cast<DWORD>(hr),
				NULL,
				reinterpret_cast<LPSTR>(&rawBuffer),
				0,
				nullptr
			);

			if (length == 0) return "No system description available.";

			std::unique_ptr<char, decltype(&LocalFree)> buffer(rawBuffer, &LocalFree);

			return std::string(buffer.get(), length);
		}

		std::string BuildMessage(HRESULT hr, std::string_view operation, std::string_view diagnostics)
		{
			std::string message = std::format(
				"Operation: {}\nHRESULT: 0x{:08x}\nDescription: {}",
				operation, static_cast<uint32_t>(hr), DescribeHRESULT(hr)
			);

			if (!diagnostics.empty())
			{
				message += "\nDiagnostics:\n";
				message += diagnostics;
			}

			return message;
		}

	}

	D3D11Exception::D3D11Exception(HRESULT hr, std::string_view operation, std::string diagnostics, std::source_location location)
		:
		D3D11Exception("D3D11 Exception", hr, operation, std::move(diagnostics), location)
	{
	}

	D3D11Exception::D3D11Exception(std::string_view type, HRESULT hr, std::string_view operation, std::string diagnostics, std::source_location location)
		:
		ViscosException(type, BuildMessage(hr, operation, diagnostics), location)
	{
	}

	D3D11DeviceRemovedException::D3D11DeviceRemovedException(HRESULT hr, HRESULT reason, std::string_view operation, std::string diagnostics, std::source_location location)
		:
		D3D11Exception(
			"D3D11 Device Removed Exception", 
			hr, 
			operation, 
			std::format("Device removal reason: 0x{:08x}\n{}", 
				static_cast<uint32_t>(reason), diagnostics
			),
			location
		),
		m_Reason(reason)
	{
	}

}
