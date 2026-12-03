#pragma once

#include "CBaseModelInfo.hpp"
#include <cstdint>

class CVehicleSeatConfig
{
public:
	char m_Pad0000[0x845];         // 0x0000
	std::uint8_t m_NumSeats;       // 0x0845
};

class CVehicleModelInfo : public CBaseModelInfo
{
public:
	char m_Pad009A[0x5E];                // 0x009A
	CVehicleSeatConfig* m_SeatConfig;    // 0x00F8
	char m_Pad0100[0xDC];                // 0x0100
	std::uint32_t m_VehicleType;         // 0x01DC (9..11 = boat)
	char m_Pad01E0[0xA0];                // 0x01E0
	std::uint32_t m_LayoutHash;          // 0x0280
};
