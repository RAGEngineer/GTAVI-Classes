#pragma once

#include <cstddef>
#include <cstdint>

class CWeaponSubAmmoFlags
{
public:
	char m_Pad0000[0x351];             // 0x0000
	std::uint8_t m_Flags;              // 0x0351 (bit 7 = 0x80)
};
static_assert(offsetof(CWeaponSubAmmoFlags, m_Flags) == 0x351);

class CWeaponArmedInfo
{
public:
	char m_Pad0000[0x10];              // 0x0000
	CWeaponSubAmmoFlags* m_SubAmmoFlags; // 0x0010
	char m_Pad0018[0xF8];              // 0x0018
	void* m_CategoryTable;             // 0x0110
	std::uint16_t m_CategoryCount;     // 0x0118
};
static_assert(offsetof(CWeaponArmedInfo, m_SubAmmoFlags) == 0x10);
static_assert(offsetof(CWeaponArmedInfo, m_CategoryTable) == 0x110);
static_assert(offsetof(CWeaponArmedInfo, m_CategoryCount) == 0x118);

class CWeaponComponentData
{
public:
	char m_Pad0000[0x28];              // 0x0000
	CWeaponArmedInfo* m_WeaponInfo;    // 0x0028
};
static_assert(offsetof(CWeaponComponentData, m_WeaponInfo) == 0x28);

class CWeapon
{
public:
	char m_Pad0000[0x18];              // 0x0000
	std::uint32_t m_WeaponEntityHandle; // 0x0018 (& 0x1FFFF, invalid == 0x1FFFF)
	std::uint32_t m_Pad001C;           // 0x001C
	CWeaponComponentData* m_ComponentData; // 0x0020
	std::uint32_t m_WeaponHash;        // 0x0028
};
static_assert(offsetof(CWeapon, m_WeaponEntityHandle) == 0x18);
static_assert(offsetof(CWeapon, m_ComponentData) == 0x20);
static_assert(offsetof(CWeapon, m_WeaponHash) == 0x28);

struct CWeaponSlotEntry
{
	CWeapon* m_PrimaryWeapon;          // +0x00
	CWeapon* m_SecondaryWeapon;        // +0x08
	char m_Pad0010[0x18];              // +0x10
};
static_assert(sizeof(CWeaponSlotEntry) == 0x28);

class CPedWeaponManager
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x19u;

	char m_Pad0000[0x88];              // 0x0000
	CWeaponSlotEntry m_Slots[1];       // 0x0088 (0x28-byte stride per mapped weapon slot)

	std::uint32_t GetPrimaryWeaponHash() const noexcept
	{
		return m_Slots[0].m_PrimaryWeapon ? m_Slots[0].m_PrimaryWeapon->m_WeaponHash : 0u;
	}
};
static_assert(offsetof(CPedWeaponManager, m_Slots) == 0x88);

class CPedWeaponAccuracyState
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x0Fu;
	static constexpr std::uint32_t kFlagFullAccuracy = (1u << 15);
	static constexpr std::uint32_t kFlagInfiniteAmmoClip = (1u << 11);

	char m_Pad0000[0x15D0];            // 0x0000
	std::uint32_t m_AccuracyFlags;     // 0x15D0 (bit 15 = full accuracy)
	std::uint32_t m_WeaponFlags;       // 0x15D4 (bit 11 = infinite ammo clip)
	char m_Pad15D8[0x58];              // 0x15D8
	std::uint32_t m_ClipStateFlags;    // 0x1630
	char m_Pad1634[0xFC];              // 0x1634
	float m_Accuracy;                  // 0x1730

	bool HasInfiniteAmmoClip() const noexcept { return (m_WeaponFlags & kFlagInfiniteAmmoClip) != 0; }

	void SetInfiniteAmmoClip(bool enabled) noexcept
	{
		if (enabled)
			m_WeaponFlags |= kFlagInfiniteAmmoClip;
		else
			m_WeaponFlags &= ~kFlagInfiniteAmmoClip;
	}
};
static_assert(offsetof(CPedWeaponAccuracyState, m_AccuracyFlags) == 0x15D0);
static_assert(offsetof(CPedWeaponAccuracyState, m_WeaponFlags) == 0x15D4);
static_assert(offsetof(CPedWeaponAccuracyState, m_ClipStateFlags) == 0x1630);
static_assert(offsetof(CPedWeaponAccuracyState, m_Accuracy) == 0x1730);
