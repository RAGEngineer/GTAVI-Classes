#pragma once

#include "../entity/fwEntity.hpp"
#include <cstddef>
#include <cstdint>

class CPlayerConfigAndLockData
{
public:
	static constexpr std::uint32_t kMaxWords = 8u;

	char m_Pad0000[0x18];                      // 0x0000
	std::uint32_t m_SpecialAbilityUnlockFlags[kMaxWords]; // 0x0018

	bool IsSpecialAbilityUnlocked(std::uint32_t abilityId) const noexcept
	{
		const std::uint32_t word = abilityId >> 5;
		if (word >= kMaxWords)
			return false;

		return (m_SpecialAbilityUnlockFlags[word] & (1u << (abilityId & 31u))) != 0;
	}
};
static_assert(offsetof(CPlayerConfigAndLockData, m_SpecialAbilityUnlockFlags) == 0x18);

class CPlayerAimData
{
public:
	char m_Pad0000[0x04E0];            // 0x0000
	rage::fwEntity* m_FreeAimTarget0;  // 0x04E0
	char m_Pad04E8[0x0A88];            // 0x04E8
	rage::fwEntity* m_FreeAimTarget1;  // 0x0F70
	char m_Pad0F78[0x0008];            // 0x0F78
	rage::fwEntity* m_AltAimTarget;    // 0x0F80
	char m_Pad0F88[0x0672];            // 0x0F88
	std::uint8_t m_IsFreeAiming;       // 0x15FA (bit 0 = IsFreeAiming)

	bool IsFreeAiming() const noexcept { return (m_IsFreeAiming & 0x01u) != 0; }
};
static_assert(offsetof(CPlayerAimData, m_FreeAimTarget0) == 0x04E0);
static_assert(offsetof(CPlayerAimData, m_FreeAimTarget1) == 0x0F70);
static_assert(offsetof(CPlayerAimData, m_AltAimTarget) == 0x0F80);
static_assert(offsetof(CPlayerAimData, m_IsFreeAiming) == 0x15FA);

class CPlayerTargetingData
{
public:
	char m_Pad0000[0x0FC0];            // 0x0000
	std::uint32_t m_LockedTargetEcsId; // 0x0FC0
	char m_Pad0FC4[0x004C];            // 0x0FC4
	std::uint8_t m_TargetFlags;        // 0x1010
};
static_assert(offsetof(CPlayerTargetingData, m_LockedTargetEcsId) == 0x0FC0);
static_assert(offsetof(CPlayerTargetingData, m_TargetFlags) == 0x1010);

class CPlayerLockOnHelper
{
public:
	char m_Pad0000[0x003C];            // 0x0000
	std::uint32_t m_HasActiveTarget;   // 0x003C
};
static_assert(offsetof(CPlayerLockOnHelper, m_HasActiveTarget) == 0x3C);
