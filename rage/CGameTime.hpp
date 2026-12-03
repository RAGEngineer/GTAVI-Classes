#pragma once

#include <cstdint>

namespace rage
{
	struct CGameClock
	{
		std::int32_t m_DayOfWeek;   // 0x0000
		std::int32_t m_DayOfMonth;  // 0x0004 (0-based)
		std::int32_t m_Month;       // 0x0008 (0-based)
		std::int32_t m_Year;        // 0x000C
		std::int32_t m_Hours;       // 0x0010
		std::int32_t m_Minutes;     // 0x0014
		std::int32_t m_Seconds;     // 0x0018
	};
	static_assert(sizeof(CGameClock) == 0x1C);

	struct CGameTimer
	{
		std::int32_t m_GameTimeMs;  // 0x0000
		char m_Pad0004[0x08];       // 0x0004
		float m_FrameTimeSec;       // 0x000C
	};
	static_assert(sizeof(CGameTimer) == 0x10);
}
