#pragma once

#include <cstddef>
#include <cstdint>

class CPlayerSpecialAbilityEntry
{
public:
	char m_Pad0000[0x00A9];            // 0x0000
	std::uint8_t m_Flags;              // 0x00A9 (bit 1 = IsActive)

	bool IsActive() const noexcept { return (m_Flags & 0x02u) != 0; }
};
static_assert(offsetof(CPlayerSpecialAbilityEntry, m_Flags) == 0xA9);

class CPlayerSpecialAbilityValues
{
public:
	char m_Pad0000[0x0040];            // 0x0000
	float m_Amount;                    // 0x0040
};
static_assert(offsetof(CPlayerSpecialAbilityValues, m_Amount) == 0x40);

class CPlayerSpecialAbilityComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x41u;
	static constexpr std::uint32_t kMaxAbilities = 8u;

	char m_Pad0000[0x0070];                                 // 0x0000
	CPlayerSpecialAbilityEntry* m_Abilities[kMaxAbilities]; // 0x0070

	bool IsAbilityActive(std::uint32_t slot) const noexcept
	{
		if (slot >= kMaxAbilities || !m_Abilities[slot])
			return false;

		return m_Abilities[slot]->IsActive();
	}
};
static_assert(offsetof(CPlayerSpecialAbilityComponent, m_Abilities) == 0x70);
