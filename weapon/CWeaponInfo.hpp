#pragma once

#include <cstdint>

class CWeaponInfoStats
{
public:
	char m_Pad0000[0x2C];              // 0x0000
	std::uint32_t m_WeaponGroup;       // 0x002C
	char m_Pad0030[0x318];             // 0x0030
	std::uint32_t m_Flags0;            // 0x0348
	std::uint32_t m_Flags1;            // 0x034C
};

class CWeaponDataHolder
{
public:
	char m_Pad0000[0x10];              // 0x0000
	CWeaponInfoStats* m_Stats;         // 0x0010
};

class CWeaponItemDescriptor
{
public:
	char m_Pad0000[0x18];              // 0x0000
	std::uint32_t m_TypeId;            // 0x0018
};

class CItemInfo
{
public:
	char m_Pad0000[0x10];                      // 0x0000
	CWeaponItemDescriptor* m_Descriptor;       // 0x0010
	char m_Pad0018[0x08];                      // 0x0018
	std::uint32_t m_Hash;                      // 0x0020 (JOAAT 32-bit)
	std::uint32_t m_Pad0024;                   // 0x0024
	CWeaponDataHolder* m_WeaponData;           // 0x0028 (non-null for weapon entries)
	char m_Pad0030[0x44];                      // 0x0030
	std::uint32_t m_CategoryFlags[8];          // 0x0074 (bit 4 == IS_WEAPON_A_GUN)

	bool HasCategoryFlag(std::uint32_t bitIndex) const noexcept
	{
		const std::uint32_t wordIdx = bitIndex >> 5;
		if (wordIdx >= 8)
			return false;
		return (m_CategoryFlags[wordIdx] & (1u << (bitIndex & 31u))) != 0;
	}

	std::uint32_t GetWeaponGroup() const noexcept
	{
		return (m_WeaponData && m_WeaponData->m_Stats) ? m_WeaponData->m_Stats->m_WeaponGroup : 0u;
	}
};

class CWeaponInfoManager
{
public:
	void* m_VTable;                    // 0x0000
	char m_Pad0008[0x0C];              // 0x0008
	std::uint32_t m_Count;             // 0x0014
	const std::uint32_t* m_ItemOffsets;// 0x0018 (offsets relative to g_ResourceHeapBase at 0x14AB83EC0)
	std::uint8_t m_bSorted;            // 0x0020
	std::uint8_t m_bFlags21;           // 0x0021

	const CItemInfo* GetItemAt(std::uint32_t index, const std::uint8_t* resourceBase) const noexcept
	{
		if (!resourceBase || !m_ItemOffsets || index >= m_Count)
			return nullptr;

		const std::uint32_t rel = m_ItemOffsets[index];
		if (!rel)
			return nullptr;

		return reinterpret_cast<const CItemInfo*>(resourceBase + rel);
	}
};
