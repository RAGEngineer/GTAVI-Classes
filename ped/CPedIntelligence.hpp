#pragma once

#include <cstddef>
#include <cstdint>

class CPedIntelligence
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x25u;
	static constexpr std::uint32_t kAccuracyAttrId = 0x42u;

	char m_Pad0000[0x38];                      // 0x0000
	float m_StaminaDepletionMultiplier;        // 0x0038 (_SET_STAMINA_DEPLETION_MULTIPLIER)
	float m_StaminaRechargeMultiplier;         // 0x003C (_SET_STAMINA_RECHARGE_MULTIPLIER)
	char m_Pad0040[0xE00];                     // 0x0040
	std::uint32_t m_JumpFlags;                 // 0x0E40 (bit 1 = IsJumping, bit 3 = jump phase)
	std::uint32_t m_Pad0E44;                   // 0x0E44
	char m_Pad0E48[0x10];                      // 0x0E48
	std::uint8_t m_ActionFlags0;               // 0x0E58 (bit 1 = IsShooting, bit 7 = IsJumping)
	std::uint8_t m_ActionFlags1;               // 0x0E59
	std::uint8_t m_Pad0E5A;                    // 0x0E5A
	std::uint8_t m_AirFlags;                   // 0x0E5B (bit 6 = IsFalling)

	bool IsShooting() const noexcept { return (m_ActionFlags0 & 0x02u) != 0u; }
	bool IsJumping() const noexcept { return ((m_JumpFlags & 0x02u) != 0u) || ((m_ActionFlags0 & 0x80u) != 0u); }
	bool IsFalling() const noexcept { return (m_AirFlags & 0x40u) != 0u; }
};
static_assert(offsetof(CPedIntelligence, m_StaminaDepletionMultiplier) == 0x38);
static_assert(offsetof(CPedIntelligence, m_StaminaRechargeMultiplier) == 0x3C);
static_assert(offsetof(CPedIntelligence, m_JumpFlags) == 0xE40);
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
