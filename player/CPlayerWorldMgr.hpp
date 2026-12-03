#pragma once

#include <cstddef>
#include <cstdint>

namespace rage
{
	class fwEntity;
}

class CNetworkPlayerSlot
{
public:
	static constexpr std::uint32_t kRttiHash = 0xD5CBB7E8u;

	char m_Pad0000[0x0010];            // 0x0000
	rage::fwEntity* m_Entity;          // 0x0010
	char m_Pad0018[0x0060];            // 0x0018
	std::uint32_t m_DeadState78;       // 0x0078
	std::uint32_t m_Pad007C;           // 0x007C
	std::uint32_t m_DeadState80;       // 0x0080
	char m_Pad0084[0x0040];            // 0x0084
	std::uint8_t m_FlagsC4;            // 0x00C4
	char m_Pad00C5[0x0005];            // 0x00C5
	std::uint8_t m_FlagsCA;            // 0x00CA
	char m_Pad00CB[0x01C5];            // 0x00CB
	std::int32_t m_PlayerIndex;        // 0x0290
	char m_Pad0294[0x008C];            // 0x0294
	std::uint8_t m_StateByte320;       // 0x0320

	bool IsDeadState() const noexcept { return m_DeadState80 != 1u; }
};
static_assert(offsetof(CNetworkPlayerSlot, m_Entity) == 0x10);
static_assert(offsetof(CNetworkPlayerSlot, m_DeadState78) == 0x78);
static_assert(offsetof(CNetworkPlayerSlot, m_DeadState80) == 0x80);
static_assert(offsetof(CNetworkPlayerSlot, m_FlagsC4) == 0xC4);
static_assert(offsetof(CNetworkPlayerSlot, m_FlagsCA) == 0xCA);
static_assert(offsetof(CNetworkPlayerSlot, m_PlayerIndex) == 0x290);
static_assert(offsetof(CNetworkPlayerSlot, m_StateByte320) == 0x320);

class CCharacterMetaComponent
{
public:
	char m_Pad0000[0x0050];            // 0x0000
	std::uint32_t* m_CharacterHashPtr; // 0x0050

	std::uint32_t GetCharacterHash() const noexcept
	{
		return m_CharacterHashPtr ? *m_CharacterHashPtr : 0u;
	}
};
static_assert(offsetof(CCharacterMetaComponent, m_CharacterHashPtr) == 0x50);

class CPlayerHealthRechargeData
{
public:
	char m_Pad0000[0x007C];            // 0x0000
	float m_HealthRechargeMultiplier;  // 0x007C
};
static_assert(offsetof(CPlayerHealthRechargeData, m_HealthRechargeMultiplier) == 0x7C);

class CPlayerHealthRechargeHolder
{
public:
	char m_Pad0000[0x0020];            // 0x0000
	CPlayerHealthRechargeData* m_RechargeData; // 0x0020
};
static_assert(offsetof(CPlayerHealthRechargeHolder, m_RechargeData) == 0x20);

class CPlayerWorldMgr
{
public:
	char m_Pad0000[0x0138];            // 0x0000
	std::uint32_t m_SecondaryPlayerId; // 0x0138
	char m_Pad013C[0x000C];            // 0x013C
	std::uint32_t m_ProofEntryCount;   // 0x0148
	std::uint32_t m_Pad014C;           // 0x014C
	void* m_ProofChunks;               // 0x0150 (stride 0x1710)
	char m_Pad0158[0x0038];            // 0x0158
	std::uint8_t m_StateByte190;       // 0x0190
	char m_Pad0191[0x0003];            // 0x0191
	std::uint32_t m_StateFlag194;      // 0x0194
};
static_assert(offsetof(CPlayerWorldMgr, m_SecondaryPlayerId) == 0x138);
static_assert(offsetof(CPlayerWorldMgr, m_ProofEntryCount) == 0x148);
static_assert(offsetof(CPlayerWorldMgr, m_ProofChunks) == 0x150);
static_assert(offsetof(CPlayerWorldMgr, m_StateByte190) == 0x190);
static_assert(offsetof(CPlayerWorldMgr, m_StateFlag194) == 0x194);
