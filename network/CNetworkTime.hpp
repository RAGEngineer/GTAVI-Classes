#pragma once

#include <cstdint>

struct CNetworkTimeGlobals
{
	static constexpr std::uintptr_t kNetworkTimeMsRva = 0x0ABBEF40u; // uint32_t
	static constexpr std::uintptr_t kIsNetworkGameRva = 0x07131D48u; // uint8_t

	static constexpr std::int32_t GetTimeDifference(std::uint32_t a, std::uint32_t b) noexcept
	{
		return static_cast<std::int32_t>(b - a);
	}
};
