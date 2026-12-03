#pragma once

#include "../rage/fwArchetype.hpp"
#include <cstddef>
#include <cstdint>

class alignas(16) CBaseModelInfo : public rage::fwArchetype
{
public:
	std::uint32_t m_TxdSlotHash;       // 0x0090
	std::uint32_t m_Pad0094;           // 0x0094
	std::uint8_t m_Flags0098;          // 0x0098
	std::uint8_t m_ModelTypeBits;      // 0x0099 (& 7 == rage::fwModelType)
	std::uint8_t m_Flags009A;          // 0x009A (& 0x7F)
	std::uint8_t m_Flags009B;          // 0x009B
	std::uint8_t m_Flags009C;          // 0x009C
	std::uint8_t m_Flags009D;          // 0x009D
	std::uint8_t m_Flags009E;          // 0x009E
	std::uint8_t m_Pad009F;            // 0x009F
	std::uint8_t m_Flags00A0;          // 0x00A0
	char m_Pad00A1[0x03];              // 0x00A1
	std::uint32_t m_AudioHash;         // 0x00A4
	void* m_Ptr00A8;                   // 0x00A8
	std::uint64_t m_Field00B0;         // 0x00B0
	std::uint16_t m_Field00B8;         // 0x00B8
	std::uint16_t m_Field00BA;         // 0x00BA (0xFFFF default)
	std::uint32_t m_Field00BC;         // 0x00BC

	rage::fwModelType GetModelType() const noexcept
	{
		return static_cast<rage::fwModelType>(m_ModelTypeBits & 7u);
	}

	bool IsObject() const noexcept { return (m_Flags52 & 0x02u) != 0u; }
	bool IsVehicle() const noexcept { return GetModelType() == rage::fwModelType::Vehicle; }
	bool IsPed() const noexcept { return GetModelType() == rage::fwModelType::Ped; }
};
static_assert(sizeof(CBaseModelInfo) == 0xC0);
static_assert(offsetof(CBaseModelInfo, m_LodDist) == 0x3C);
static_assert(offsetof(CBaseModelInfo, m_ModelId) == 0x5C);
static_assert(offsetof(CBaseModelInfo, m_HashKey) == 0x60);
static_assert(offsetof(CBaseModelInfo, m_NameHash) == 0x68);
static_assert(offsetof(CBaseModelInfo, m_ModelTypeBits) == 0x99);
