#include "D3D11Diagnostics.h"

namespace Viscos {

	void D3D11Diagnostics::Attach(ID3D11Device* device)
	{
#ifndef NDEBUG
		if (device)
		{
			(void)device->QueryInterface(
				IID_PPV_ARGS(
					m_InfoQueue.ReleaseAndGetAddressOf()
				)
			);
		}
#endif
	}

	uint64_t D3D11Diagnostics::Mark() const noexcept
	{
#ifndef NDEBUG
		if (m_InfoQueue)
		{
			return m_InfoQueue->GetNumStoredMessagesAllowedByRetrievalFilter();
		}
#endif

		return 0;
	}

	std::string D3D11Diagnostics::CollectSince(uint64_t mark) const
	{
		std::string result;

#ifndef NDEBUG
		if (!m_InfoQueue)
			return result;

		const auto count = Mark();

		for (uint64_t i = mark; i < count; ++i)
		{
			SIZE_T length = 0;
			m_InfoQueue->GetMessage(i, nullptr, &length);

			if (length == 0) continue;

			std::vector<std::byte> buffer(length);

			auto* message = reinterpret_cast<D3D11_MESSAGE*>(buffer.data());

			if (SUCCEEDED(m_InfoQueue->GetMessage(i, message, &length)))
			{
				if (message->pDescription)
				{
					result += message->pDescription;
					result += "\n";
				}
			}
		}
#endif

		return result;
	}

}
