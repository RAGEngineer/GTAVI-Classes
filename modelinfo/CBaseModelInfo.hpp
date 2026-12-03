#pragma once

#include "../rage/fwArchetype.hpp"
#include <cstdint>

class CBaseModelInfo
{
public:
	char m_Pad0000[0x60];          // 0x0000
	std::uint64_t m_HashKey;       // 0x0060 (mm3_lo64 model key)
	char m_Pad0068[0x31];          // 0x0068
	std::uint8_t m_ModelTypeBits;  // 0x0099 (& 7 == rage::fwModelType)

	rage::fwModelType GetModelType() const noexcept
	{
		return static_cast<rage::fwModelType>(m_ModelTypeBits & 7u);
	}

	bool IsVehicle() const noexcept { return GetModelType() == rage::fwModelType::Vehicle; }
	bool IsPed() const noexcept { return GetModelType() == rage::fwModelType::Ped; }
};
