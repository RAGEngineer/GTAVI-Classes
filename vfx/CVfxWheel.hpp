#pragma once

#include <cstddef>
#include <cstdint>

struct CVfxWheelInfo
{
	float m_Field0000;                 // 0x0000
	std::uint32_t m_SmokePtfxHash;     // 0x0004
	float m_SlipMultiplier;            // 0x0008
	float m_SkidThreshMin;             // 0x000C
	float m_SkidThreshMax;             // 0x0010
	char m_Pad0014[0x10];              // 0x0014
	std::uint8_t m_SlickSmokeEnabled;  // 0x0024
	char m_Pad0025[0x03];              // 0x0025
	std::uint32_t m_SlickPtfxHash;     // 0x0028
	float m_SlickThresh0;              // 0x002C
	float m_SlickThresh1;              // 0x0030
	float m_SlickCooldownSec;          // 0x0034
	float m_SlickSpeedThresh;          // 0x0038
	float m_SlickSpinThresh;           // 0x003C
	float m_SlickScaleMin;             // 0x0040
	float m_SlickScaleMax;             // 0x0044
};
static_assert(offsetof(CVfxWheelInfo, m_SmokePtfxHash) == 0x04);
static_assert(offsetof(CVfxWheelInfo, m_SlipMultiplier) == 0x08);
static_assert(offsetof(CVfxWheelInfo, m_SkidThreshMin) == 0x0C);
static_assert(offsetof(CVfxWheelInfo, m_SkidThreshMax) == 0x10);
static_assert(offsetof(CVfxWheelInfo, m_SlickSmokeEnabled) == 0x24);
static_assert(offsetof(CVfxWheelInfo, m_SlickPtfxHash) == 0x28);

struct CVfxWheelIndices
{
	std::uint32_t m_SkidId;            // 0x0000
	std::uint32_t m_WheelInfoId;       // 0x0004
	std::uint32_t m_TrailId;           // 0x0008
};
static_assert(sizeof(CVfxWheelIndices) == 0x0C);
static_assert(offsetof(CVfxWheelIndices, m_SkidId) == 0x00);
static_assert(offsetof(CVfxWheelIndices, m_WheelInfoId) == 0x04);
static_assert(offsetof(CVfxWheelIndices, m_TrailId) == 0x08);

struct CVfxWheelSkidInfo
{
	std::uint32_t m_DecalId;           // 0x0000
	float m_SlipThreshMin;             // 0x0004
	float m_SlipThreshMax;             // 0x0008
	float m_RollThreshMin;             // 0x000C
	float m_RollThreshMax;             // 0x0010
	float m_WidthScale;                // 0x0014
	std::uint32_t m_Field0018;         // 0x0018
	std::uint32_t m_ColorRgb;          // 0x001C (rage::Color32 low 24 bits: 0x00RRGGBB)
	std::uint8_t m_Alpha1Min;          // 0x0020
	std::uint8_t m_Alpha2Min;          // 0x0021
	std::uint8_t m_Alpha1Max;          // 0x0022
	std::uint8_t m_Alpha2Max;          // 0x0023
	float m_Field0024;                 // 0x0024
	float m_Field0028;                 // 0x0028
	float m_Field002C;                 // 0x002C
	std::uint32_t m_Field0030;         // 0x0030
};
static_assert(sizeof(CVfxWheelSkidInfo) == 0x34);
static_assert(offsetof(CVfxWheelSkidInfo, m_DecalId) == 0x00);
static_assert(offsetof(CVfxWheelSkidInfo, m_SlipThreshMin) == 0x04);
static_assert(offsetof(CVfxWheelSkidInfo, m_RollThreshMin) == 0x0C);
static_assert(offsetof(CVfxWheelSkidInfo, m_WidthScale) == 0x14);
static_assert(offsetof(CVfxWheelSkidInfo, m_ColorRgb) == 0x1C);
static_assert(offsetof(CVfxWheelSkidInfo, m_Alpha1Min) == 0x20);
static_assert(offsetof(CVfxWheelSkidInfo, m_Alpha2Max) == 0x23);

struct CVfxWheelTrailInfo
{
	std::uint8_t m_Enabled;            // 0x0000
	std::uint8_t m_ColRMin;            // 0x0001
	std::uint8_t m_ColGMin;            // 0x0002
	std::uint8_t m_ColBMin;            // 0x0003
	std::uint8_t m_ColRMax;            // 0x0004
	std::uint8_t m_ColGMax;            // 0x0005
	std::uint8_t m_ColBMax;            // 0x0006
	std::uint8_t m_Pad0007;            // 0x0007
	float m_ScaleMin;                  // 0x0008
	float m_ScaleMax;                  // 0x000C
	float m_FadeDistMin;               // 0x0010
	float m_FadeDistMax;               // 0x0014
	std::uint8_t m_Pad0018[0x08];      // 0x0018
};
static_assert(sizeof(CVfxWheelTrailInfo) == 0x20);
static_assert(offsetof(CVfxWheelTrailInfo, m_Enabled) == 0x00);
static_assert(offsetof(CVfxWheelTrailInfo, m_ColRMin) == 0x01);
static_assert(offsetof(CVfxWheelTrailInfo, m_ColGMin) == 0x02);
static_assert(offsetof(CVfxWheelTrailInfo, m_ColBMin) == 0x03);
static_assert(offsetof(CVfxWheelTrailInfo, m_ColRMax) == 0x04);
static_assert(offsetof(CVfxWheelTrailInfo, m_ColGMax) == 0x05);
static_assert(offsetof(CVfxWheelTrailInfo, m_ColBMax) == 0x06);
static_assert(offsetof(CVfxWheelTrailInfo, m_ScaleMin) == 0x08);
static_assert(offsetof(CVfxWheelTrailInfo, m_ScaleMax) == 0x0C);
static_assert(offsetof(CVfxWheelTrailInfo, m_FadeDistMin) == 0x10);
static_assert(offsetof(CVfxWheelTrailInfo, m_FadeDistMax) == 0x14);

template <typename T>
struct CVfxWheelMapEntry
{
	std::uint32_t m_Key;               // 0x0000
	std::uint32_t m_Pad0004;           // 0x0004
	T* m_Value;                        // 0x0008
};
static_assert(sizeof(CVfxWheelMapEntry<CVfxWheelTrailInfo>) == 0x10);
static_assert(offsetof(CVfxWheelMapEntry<CVfxWheelTrailInfo>, m_Value) == 0x08);

template <typename T>
struct CVfxWheelMap
{
	std::uint64_t m_Flags;             // 0x0000
	CVfxWheelMapEntry<T>* m_Items;     // 0x0008
	std::uint16_t m_Count;             // 0x0010
	std::uint16_t m_Capacity;          // 0x0012
	std::uint32_t m_Pad0014;           // 0x0014
};
static_assert(sizeof(CVfxWheelMap<CVfxWheelTrailInfo>) == 0x18);
static_assert(offsetof(CVfxWheelMap<CVfxWheelTrailInfo>, m_Items) == 0x08);
static_assert(offsetof(CVfxWheelMap<CVfxWheelTrailInfo>, m_Count) == 0x10);

class CVfxWheel
{
public:
	CVfxWheelMap<void> m_Map00;                // 0x0000
	CVfxWheelMap<CVfxWheelIndices> m_Entries;  // 0x0018
	CVfxWheelMap<CVfxWheelSkidInfo> m_Skids;   // 0x0030
	CVfxWheelMap<CVfxWheelInfo> m_WheelInfos;  // 0x0048
	CVfxWheelMap<CVfxWheelTrailInfo> m_Trails; // 0x0060
	char m_Pad0078[0x100];                     // 0x0078
};
static_assert(sizeof(CVfxWheel) == 0x178);
static_assert(offsetof(CVfxWheel, m_Entries) == 0x0018);
static_assert(offsetof(CVfxWheel, m_Skids) == 0x0030);
static_assert(offsetof(CVfxWheel, m_WheelInfos) == 0x0048);
static_assert(offsetof(CVfxWheel, m_Trails) == 0x0060);
