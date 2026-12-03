#pragma once

#include <cstddef>
#include <cstdint>

class CPedIntelligence
{
public:
	static constexpr std::uint32_t kAccuracyAttrId = 0x42u;

	char m_Pad0000[0xE40];             // 0x0000
	std::uintptr_t m_JumpData;         // 0x0E40
	char m_Pad0E48[0x10];              // 0x0E48
	std::uint8_t m_ActionFlags0;       // 0x0E58 (bit 1 = IsShooting)
	std::uint8_t m_ActionFlags1;       // 0x0E59 (bit 7)
	std::uint8_t m_Pad0E5A;            // 0x0E5A
	std::uint8_t m_AirFlags;           // 0x0E5B (bit 6 = IsFalling)

	bool IsShooting() const noexcept { return (m_ActionFlags0 & 0x02u) != 0; }
	bool IsFalling() const noexcept { return (m_AirFlags & 0x40u) != 0; }
};
static_assert(offsetof(CPedIntelligence, m_JumpData) == 0xE40);
static_assert(offsetof(CPedIntelligence, m_ActionFlags0) == 0xE58);
static_assert(offsetof(CPedIntelligence, m_ActionFlags1) == 0xE59);
static_assert(offsetof(CPedIntelligence, m_AirFlags) == 0xE5B);

class CPedCombatSubData
{
public:
	char m_Pad0000[0x20];              // 0x0000
	std::uint32_t m_CombatValue;       // 0x0020
};
static_assert(offsetof(CPedCombatSubData, m_CombatValue) == 0x20);

class CPedCombatComponent
{
public:
	char m_Pad0000[0x10A0];            // 0x0000
	std::uint8_t m_CombatMovementData; // 0x10A0
	char m_Pad10A1[0xB47];             // 0x10A1
	CPedCombatSubData* m_CombatData;   // 0x1BE8
};
static_assert(offsetof(CPedCombatComponent, m_CombatMovementData) == 0x10A0);
static_assert(offsetof(CPedCombatComponent, m_CombatData) == 0x1BE8);
