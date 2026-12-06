#pragma once

#include "CBaseModelInfo.hpp"
#include "../rage/atString.hpp"
#include <cstddef>
#include <cstdint>

class CVehicleSeatConfig
{
public:
	char m_Pad0000[0x845];                        // 0x0000
	std::uint8_t m_NumSeats;                      // 0x0845
	std::uint8_t m_Pad0846[2];                    // 0x0846
	char m_Array0848[0x10];                       // 0x0848
	char m_Array0858[0x10];                       // 0x0858
	char m_Pad0868[0x38];                         // 0x0868
	void* m_Ptr08A0;                              // 0x08A0
	std::uint16_t m_Count08A8;                    // 0x08A8
	std::uint16_t m_Capacity08AA;                 // 0x08AA
	std::uint32_t m_Pad08AC;                      // 0x08AC
	void* m_Ptr08B0;                              // 0x08B0
	std::uint16_t m_Count08B8;                    // 0x08B8
	std::uint16_t m_Capacity08BA;                 // 0x08BA
	std::uint32_t m_Pad08BC;                      // 0x08BC
	std::uint32_t m_Capacity08C0;                 // 0x08C0
	std::uint32_t m_Count08C4;                    // 0x08C4
	void* m_Ptr08C8;                              // 0x08C8
	std::uint16_t m_Field08D0;                    // 0x08D0
	std::uint8_t m_Flags08D2;                     // 0x08D2
	char m_Pad08D3[0x0C];                         // 0x08D3
	std::uint8_t m_Field08DF;                     // 0x08DF
};
static_assert(sizeof(CVehicleSeatConfig) == 0x8E0);

class alignas(16) CVehicleModelInfo : public CBaseModelInfo
{
public:
	char m_Pad00C0[0x38];                         // 0x00C0
	CVehicleSeatConfig* m_SeatConfig;             // 0x00F8 (0x8E0 struct)
	float m_LodDistances[6];                      // 0x0100
	std::uint32_t m_GameNameHash;                 // 0x0118
	std::uint32_t m_MakeNameHash;                 // 0x011C
	std::uint32_t m_Field0120;                    // 0x0120
	std::uint32_t m_Pad0124;                      // 0x0124
	rage::atArray<std::uint32_t> m_Rewards;       // 0x0128
	std::uint32_t m_RewardHash0138;               // 0x0138
	char m_Pad013C[0x14];                         // 0x013C
	rage::atArray<std::uint32_t> m_Array0150;     // 0x0150
	rage::atArray<std::uint32_t> m_Array0160;     // 0x0160
	rage::atArray<std::uint32_t> m_Array0170;     // 0x0170
	rage::atArray<std::uint32_t> m_Array0180;     // 0x0180
	std::uint32_t m_Field0190;                    // 0x0190
	char m_Pad0194[0x48];                         // 0x0194
	std::uint32_t m_VehicleType;                  // 0x01DC (0=car, 2=train, 9..11=boat)
	std::uint32_t m_Swankness;                    // 0x01E0
	std::uint32_t m_WheelType;                    // 0x01E4
	std::uint32_t m_NmBraceOverrideSetHash;       // 0x01E8
	float m_WheelScale;                           // 0x01EC
	float m_WheelScaleRear;                       // 0x01F0
	float m_WheelScaleDup[2];                     // 0x01F4
	float m_Field01FC;                            // 0x01FC
	float m_DefaultBodyHealth;                    // 0x0200 (1000.0f default)
	float m_Field0204;                            // 0x0204
	bool m_Flag0208;                              // 0x0208
	bool m_Flag0209;                              // 0x0209
	std::uint16_t m_Pad020A;                      // 0x020A
	float m_Field020C[2];                         // 0x020C
	std::uint32_t m_Pad0214;                      // 0x0214
	float m_SteerWheelMult;                       // 0x0218
	char m_Pad021C[0x08];                         // 0x021C
	float m_PretendOccupantsScale;                // 0x0224
	float m_VisibleSpawnDistScale;                // 0x0228
	float m_WeaponForceMult;                      // 0x022C
	std::uint32_t m_Pad0230;                      // 0x0230
	std::uint32_t m_Frequency;                    // 0x0234
	std::uint32_t m_Field0238;                    // 0x0238 (0x3FFFFF default)
	std::uint32_t m_Field023C;                    // 0x023C (0x3FFFFF default)
	std::uint32_t m_Field0240;                    // 0x0240 (0x3FFFFF default)
	std::uint32_t m_AudioNameHash;                // 0x0244
	bool m_Flag0248;                              // 0x0248
	char m_Pad0249[0x03];                         // 0x0249
	std::uint32_t m_Field024C;                    // 0x024C
	std::uint32_t m_AnimConvRoofNameHash;         // 0x0250
	std::uint32_t m_Field0254;                    // 0x0254
	float m_Field0258;                            // 0x0258
	std::uint32_t m_Pad025C;                      // 0x025C
	rage::atArray<std::uint32_t> m_Array0260;     // 0x0260
	char m_Pad0270[0x10];                         // 0x0270
	std::uint32_t m_LayoutHash;                   // 0x0280
	std::uint32_t m_PovTuningInfoHash;            // 0x0284
	char m_Pad0288[0x0C];                         // 0x0288
	std::uint32_t m_Field0294;                    // 0x0294
	char m_Pad0298[0x10];                         // 0x0298
	rage::atArray<float[4]> m_Array02A8;          // 0x02A8
	char m_Pad02B8[0x70];                         // 0x02B8
	std::uint8_t m_Field0328;                     // 0x0328
	bool m_Flag0329;                              // 0x0329
	std::uint16_t m_Pad032A;                      // 0x032A
	float m_Field032C;                            // 0x032C
	std::uint32_t m_Field0330;                    // 0x0330
	float m_Field0334[3];                         // 0x0334
	float m_Field0340;                            // 0x0340
	char m_Pad0344[0x0C];                         // 0x0344
	float m_Vec0350[4];                           // 0x0350
	float m_Field0360[3];                         // 0x0360
	std::uint32_t m_Hash036C;                     // 0x036C
	float m_Field0370[2];                         // 0x0370
	char m_Pad0378[0x08];                         // 0x0378
	float m_ExtraVecs0380[2][4];                  // 0x0380
	std::int32_t m_ExtraVecCount03A0;             // 0x03A0
	char m_Pad03A4[0x0C];                         // 0x03A4
	std::uint32_t m_Field03B0;                    // 0x03B0
	std::uint32_t m_Pad03B4;                      // 0x03B4
	void* m_Ptr03B8;                              // 0x03B8
	std::uint32_t m_Flags03C0;                    // 0x03C0
	std::uint16_t m_MaxNum;                       // 0x03C4
	std::uint16_t m_Field03C6;                    // 0x03C6
	std::int16_t m_HandlingIndex;                 // 0x03C8
	char m_Pad03CA[0x04];                         // 0x03CA
	std::uint8_t m_EnvEffScales[4];               // 0x03CE
	std::uint8_t m_DirtLevelMin;                  // 0x03D2
	std::uint8_t m_DirtLevelMax;                  // 0x03D3
	std::uint8_t m_DamageMapScale;                // 0x03D4
	std::uint8_t m_DamageOffsetScale;             // 0x03D5
	std::uint8_t m_IdenticalModelSpawnDistance;   // 0x03D6
	std::uint8_t m_MaxNumOfSameColor;             // 0x03D7
	char m_Pad03D8[0x02];                         // 0x03D8
	std::uint8_t m_ClassAndPlateBits;             // 0x03DA (& 0x1F = vehicleClass)
	std::uint8_t m_VehicleAttrBits;               // 0x03DB (bits 3..5 = joy/sunday/bodyColor)
	std::uint32_t m_Pad03DC;                      // 0x03DC
	float m_MinSeatHeight;                        // 0x03E0
	char m_Pad03E4[0x0C];                         // 0x03E4
	float m_LockOnPositionOffset[4];              // 0x03F0
	float m_Field0400;                            // 0x0400
	std::uint32_t m_Flags[7];                     // 0x0404 (205-bit vehicle flags)
	void* m_Ptr0420;                              // 0x0420
	char m_Pad0428[0x08];                         // 0x0428

	std::uint8_t GetVehicleClass() const noexcept { return m_ClassAndPlateBits & 0x1Fu; }
	std::uint8_t GetPlateTypeBits() const noexcept { return (m_ClassAndPlateBits >> 5u) & 0x03u; }

	bool HasFlag(std::uint32_t bitIndex) const noexcept
	{
		return (bitIndex < 224u) && ((m_Flags[bitIndex >> 5] & (1u << (bitIndex & 31u))) != 0u);
	}
};
static_assert(sizeof(CVehicleModelInfo) == 0x430);
static_assert(offsetof(CVehicleModelInfo, m_SeatConfig) == 0xF8);
static_assert(offsetof(CVehicleModelInfo, m_GameNameHash) == 0x118);
static_assert(offsetof(CVehicleModelInfo, m_MakeNameHash) == 0x11C);
static_assert(offsetof(CVehicleModelInfo, m_VehicleType) == 0x1DC);
static_assert(offsetof(CVehicleModelInfo, m_LayoutHash) == 0x280);
static_assert(offsetof(CVehicleModelInfo, m_HandlingIndex) == 0x3C8);
static_assert(offsetof(CVehicleModelInfo, m_ClassAndPlateBits) == 0x3DA);
static_assert(offsetof(CVehicleModelInfo, m_Flags) == 0x404);
