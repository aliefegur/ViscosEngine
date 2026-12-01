#pragma once

#include "Viscos/Core/Exception.h"

namespace Viscos {

	class D3D11Exception : public ViscosException
	{
	public:
		D3D11Exception(HRESULT hr, std::string_view operation, std::string diagnostics = {}, std::source_location location = std::source_location::current());

		HRESULT GetErrorCode() const noexcept { return m_HResult; }

	protected:
		D3D11Exception(std::string_view type, HRESULT hr, std::string_view operation, std::string diagnostics, std::source_location location);

	private:
		HRESULT m_HResult;
	};

	class D3D11DeviceRemovedException : public D3D11Exception
	{
	public:
		D3D11DeviceRemovedException(HRESULT hr, HRESULT reason, std::string_view operation, std::string diagnostics = {}, std::source_location location = std::source_location::current());

		HRESULT GetRemovalReason() const noexcept { return m_Reason; }

	private:
		HRESULT m_Reason;
	};

}
