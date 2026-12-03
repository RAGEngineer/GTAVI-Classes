#pragma once

#include "CPlayerSpecialAbility.hpp"
#include "CPlayerTargeting.hpp"
#include "CPlayerWorldMgr.hpp"
#include "CWanted.hpp"
#include <cstddef>
#include <cstdint>

class CPlayerInfo
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x4Au;

	char m_Pad0000[0x56F0];            // 0x0000
	std::uint32_t m_PlayerNetworkId;   // 0x56F0
	char m_Pad56F4[0x0838];            // 0x56F4
	std::uint32_t m_WantedLevel;       // 0x5F2C
	char m_Pad5F30[0x6D34];            // 0x5F30
	std::uint8_t m_CrimeAndIgnoreFlags;// 0xCC64 (bit 2)

	bool IsCrimeOrPoliceIgnored() const noexcept { return (m_CrimeAndIgnoreFlags & 0x04u) != 0; }
};
static_assert(offsetof(CPlayerInfo, m_PlayerNetworkId) == 0x56F0);
static_assert(offsetof(CPlayerInfo, m_WantedLevel) == 0x5F2C);
static_assert(offsetof(CPlayerInfo, m_CrimeAndIgnoreFlags) == 0xCC64);

class CPlayerEntityComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x33u;

	char m_Pad0000[0x1080];                          // 0x0000
	CPlayerConfigAndLockData* m_ConfigAndLockData;   // 0x1080
	char m_Pad1088[0x0028];                          // 0x1088
	CPlayerAimData* m_AimData;                       // 0x10B0
	char m_Pad10B8[0x0010];                          // 0x10B8
	CPlayerTargetingData* m_TargetingData;           // 0x10C8
	char m_Pad10D0[0x0018];                          // 0x10D0
	CPlayerLockOnHelper* m_LockOnHelper;             // 0x10E8

	bool IsFreeAiming() const noexcept { return m_AimData && m_AimData->IsFreeAiming(); }
	std::uint32_t GetLockedTargetEcsId() const noexcept { return m_TargetingData ? m_TargetingData->m_LockedTargetEcsId : 0u; }
	bool HasActiveLockTarget() const noexcept { return m_LockOnHelper && m_LockOnHelper->m_HasActiveTarget != 0; }
};
static_assert(offsetof(CPlayerEntityComponent, m_ConfigAndLockData) == 0x1080);
static_assert(offsetof(CPlayerEntityComponent, m_AimData) == 0x10B0);
static_assert(offsetof(CPlayerEntityComponent, m_TargetingData) == 0x10C8);
static_assert(offsetof(CPlayerEntityComponent, m_LockOnHelper) == 0x10E8);
