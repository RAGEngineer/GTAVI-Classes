#pragma once

#include "CNetGamePlayer.hpp"
#include "rlGamerInfo.hpp"

#include <cstdint>

struct CNetworkPlayerGlobals
{
	static constexpr std::uintptr_t kActiveLocalGamerIndexRva = 0x06C31B50u; // int32_t
	static constexpr std::uintptr_t kIsNetworkGameRva = 0x07131D48u;         // uint8_t
	static constexpr std::uintptr_t kLocalAgeRestrictionsRva = 0x09848BE2u;  // uint8_t[4] stride 8
	static constexpr std::uintptr_t kLocalGamerInfoRva = rage::rlGamerInfo::kLocalGamerInfoRva;
	static constexpr std::uintptr_t kLocalPresenceArrayRva = rage::rlPresenceGamer::kLocalPresenceArrayRva;
};
