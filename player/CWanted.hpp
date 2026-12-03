#pragma once

#include <cstddef>
#include <cstdint>

class CWantedFlags
{
public:
	static constexpr std::uint32_t kEveryoneIgnoreMask = (1u << 6);  // 0x0040
	static constexpr std::uint32_t kPoliceIgnoreMask = (1u << 11);   // 0x0800
	static constexpr std::uint32_t kWantedModeMask = (1u << 26);     // 0x04000000

	char m_Pad0000[0x10];              // 0x0000
	std::uint32_t m_WantedIgnoreFlags; // 0x0010

	bool IsEveryoneIgnored() const noexcept { return (m_WantedIgnoreFlags & kEveryoneIgnoreMask) != 0; }
	bool IsPoliceIgnored() const noexcept { return (m_WantedIgnoreFlags & kPoliceIgnoreMask) != 0; }

	void SetEveryoneIgnored(bool ignore) noexcept
	{
		if (ignore)
			m_WantedIgnoreFlags |= kEveryoneIgnoreMask;
		else
			m_WantedIgnoreFlags &= ~kEveryoneIgnoreMask;
	}

	void SetPoliceIgnored(bool ignore) noexcept
	{
		if (ignore)
			m_WantedIgnoreFlags |= kPoliceIgnoreMask;
		else
			m_WantedIgnoreFlags &= ~kPoliceIgnoreMask;
	}
};
static_assert(offsetof(CWantedFlags, m_WantedIgnoreFlags) == 0x10);
