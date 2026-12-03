#pragma once

#include "rlGamerInfo.hpp"
#include "../player/CPlayerWorldMgr.hpp"

#include <cstdint>

using CNetPlayerSlot = CNetworkPlayerSlot;

namespace net
{
	inline bool IsPlayerIndexActiveSp(std::uint8_t playerIndex) noexcept
	{
		return playerIndex == 0u;
	}

	inline bool IsPlayerIndexValid(std::uint8_t playerIndex) noexcept
	{
		return playerIndex < 0x20u;
	}
}
