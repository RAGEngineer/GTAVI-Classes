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

	static constexpr std::uint32_t kFlagDisableAmbientMeleeMove = (1u << 4);
	static constexpr std::uint32_t kFlagEveryoneIgnorePlayer = (1u << 6);
	static constexpr std::uint32_t kFlagPoliceIgnorePlayer = (1u << 11);
	static constexpr std::uint32_t kFlag14DisableWantedLevel = (1u << 5);

	char m_Pad0000[0x0008];            // 0x0000
	std::uintptr_t m_PedTaggedPtr;     // 0x0008 (& ~0xFull -> CPed*)
	std::uint32_t m_PlayerFlags10;     // 0x0010
	std::uint32_t m_PlayerFlags14;     // 0x0014
	char m_Pad0018[0x56D8];            // 0x0018
	std::uint32_t m_PlayerNetworkId;   // 0x56F0
	char m_Pad56F4[0x01DC];            // 0x56F4
	std::uint32_t m_OwnedVehicle0;     // 0x58D0
	char m_Pad58D4[0x01DC];            // 0x58D4
	std::uint32_t m_OwnedVehicle1;     // 0x5AB0
	char m_Pad5AB4[0x0474];            // 0x5AB4
	std::int32_t m_MinWantedLevel;     // 0x5F28
	std::uint32_t m_WantedLevel;       // 0x5F2C
	char m_Pad5F30[0x6D34];            // 0x5F30
	std::uint8_t m_CrimeAndIgnoreFlags;// 0xCC64 (bit 2)

	bool IsCrimeOrPoliceIgnored() const noexcept { return (m_CrimeAndIgnoreFlags & 0x04u) != 0; }
	bool IsPoliceIgnored() const noexcept { return (m_PlayerFlags10 & kFlagPoliceIgnorePlayer) != 0 || IsCrimeOrPoliceIgnored(); }
	bool IsEveryoneIgnored() const noexcept { return (m_PlayerFlags10 & kFlagEveryoneIgnorePlayer) != 0; }
	bool IsWantedDisabled() const noexcept { return (m_PlayerFlags14 & kFlag14DisableWantedLevel) != 0; }

	void SetPoliceIgnore(bool enabled) noexcept
	{
		if (enabled)
			m_PlayerFlags10 |= kFlagPoliceIgnorePlayer;
		else
			m_PlayerFlags10 &= ~kFlagPoliceIgnorePlayer;
	}

	void SetEveryoneIgnore(bool enabled) noexcept
	{
		if (enabled)
			m_PlayerFlags10 |= kFlagEveryoneIgnorePlayer;
		else
			m_PlayerFlags10 &= ~kFlagEveryoneIgnorePlayer;
	}

	void SetDisableWanted(bool enabled) noexcept
	{
		if (enabled)
			m_PlayerFlags14 |= kFlag14DisableWantedLevel;
		else
			m_PlayerFlags14 &= ~kFlag14DisableWantedLevel;
	}
};
static_assert(offsetof(CPlayerInfo, m_PedTaggedPtr) == 0x08);
static_assert(offsetof(CPlayerInfo, m_PlayerFlags10) == 0x10);
static_assert(offsetof(CPlayerInfo, m_PlayerFlags14) == 0x14);
static_assert(offsetof(CPlayerInfo, m_PlayerNetworkId) == 0x56F0);
static_assert(offsetof(CPlayerInfo, m_OwnedVehicle0) == 0x58D0);
static_assert(offsetof(CPlayerInfo, m_OwnedVehicle1) == 0x5AB0);
static_assert(offsetof(CPlayerInfo, m_MinWantedLevel) == 0x5F28);
static_assert(offsetof(CPlayerInfo, m_WantedLevel) == 0x5F2C);
static_assert(offsetof(CPlayerInfo, m_CrimeAndIgnoreFlags) == 0xCC64);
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
