#pragma once

#include <cstddef>
#include <cstdint>

class CRipples
{
public:
	char pad_0000[0x153C];             // 0x0000
	std::int32_t m_RippleCount0;       // 0x153C (checked > 0 in PuddleShaderCBuffer & PuddlePack)
	char pad_1540[0x1500];             // 0x1540
	std::int32_t m_RippleCount1;       // 0x2A40
	char pad_2A44[0x1500];             // 0x2A44
	std::int32_t m_RippleCount2;       // 0x3F44
	char pad_3F48[0x4098];             // 0x3F48
	std::uint8_t m_DrawPlayerRipples;  // 0x7FE0 (default 1)
	char pad_7FE1[0x5F];               // 0x7FE1
	float m_MaxSize;                   // 0x8040 (puddles.ripples.maxsize, default 0.012f)
	float m_MinSize;                   // 0x8044 (puddles.ripples.minsize, default 0.02f)
	float m_MinDuration;               // 0x8048 (puddles.ripples.minduration, default 4.0f)
	float m_MaxDuration;               // 0x804C (puddles.ripples.maxduration, default 5.0f)
	float m_Speed;                     // 0x8050 (puddles.ripples.speed, default 10.0f)
	float m_WindMaxBumpStrength;       // 0x8054 (puddles.ripples.windstrength, default 0.12f)
	float m_Reserved8058;              // 0x8058
	float m_RainDropFactor;            // 0x805C (puddles.ripples.dropfactor)
	float m_RippleBumpStrength;        // 0x8060 (puddles.ripples.ripplestrength, default 0.7f)
	char pad_8064[0x0C];               // 0x8064
	float m_MapSize;                   // 0x8070 (default 1.0f)
	float m_PlayerMapSize;             // 0x8074 (puddles.ripples.playermapsize, default 15.0f)
	float m_PlayerSpeed;               // 0x8078 (puddles.ripples.playerspeed, default 5.0f)
	char pad_807C[0x34];               // 0x807C
	float m_WindDamping;               // 0x80B0 (puddles.ripples.winddamping, default 0.05f)
	char pad_80B4[0x0C];               // 0x80B4
};
static_assert(sizeof(CRipples) == 0x80C0);
static_assert(offsetof(CRipples, m_RippleCount0) == 0x153C);
static_assert(offsetof(CRipples, m_DrawPlayerRipples) == 0x7FE0);
static_assert(offsetof(CRipples, m_MaxSize) == 0x8040);
static_assert(offsetof(CRipples, m_Speed) == 0x8050);
static_assert(offsetof(CRipples, m_RippleBumpStrength) == 0x8060);
static_assert(offsetof(CRipples, m_PlayerMapSize) == 0x8074);
static_assert(offsetof(CRipples, m_WindDamping) == 0x80B0);

class CPuddlePass
{
public:
	std::uint16_t m_PuddleBumpVar;        // 0x0000
	std::uint16_t m_PuddleMaskVar;        // 0x0002
	std::uint16_t m_Reserved04;           // 0x0004
	std::uint8_t m_Technique;             // 0x0006
	char pad_0007[0x59];                  // 0x0007
	float m_Scale;                        // 0x0060 (puddles.scale, default 0.06f)
	float m_Range;                        // 0x0064 (puddles.range, default 0.03f)
	float m_Depth;                        // 0x0068 (puddles.depth, default 0.65f)
	float m_DepthTest;                    // 0x006C (puddles.depthtest, default 0.0f)
	float m_Reflectivity;                 // 0x0070 (puddles.reflectivity, default 1.0f)
	float m_ReflectTransitionPoint;       // 0x0074 (default ~0.6f)
	std::uint8_t m_UseRippleGen;          // 0x0078 (bool, default 1)
	std::uint8_t m_UsePuddleMask;         // 0x0079 (bool, default 1)
	char pad_007A[0x02];                  // 0x007A
	float m_MinAlpha;                     // 0x007C (default 0.8f)
	float m_AoCutoff;                     // 0x0080 (default 0.2f)
	char pad_0084[0x0C];                  // 0x0084 (state block handles)
	CRipples* m_Ripples;                  // 0x0090
	void* m_Splashes;                     // 0x0098
	float m_WeatherSyncedParams[6];       // 0x00A0 (copied from CWeather+0x554..0x568)
};
static_assert(sizeof(CPuddlePass) == 0xB8);
static_assert(offsetof(CPuddlePass, m_Scale) == 0x0060);
static_assert(offsetof(CPuddlePass, m_Range) == 0x0064);
static_assert(offsetof(CPuddlePass, m_Depth) == 0x0068);
static_assert(offsetof(CPuddlePass, m_DepthTest) == 0x006C);
static_assert(offsetof(CPuddlePass, m_Reflectivity) == 0x0070);
static_assert(offsetof(CPuddlePass, m_UseRippleGen) == 0x0078);
static_assert(offsetof(CPuddlePass, m_MinAlpha) == 0x007C);
static_assert(offsetof(CPuddlePass, m_Ripples) == 0x0090);
static_assert(offsetof(CPuddlePass, m_WeatherSyncedParams) == 0x00A0);

// Global puddle & wet-road shader parameters block in .bss (RVA 0x876F880 in vox.exe)
class CPuddleGlobals
{
public:
	float m_Param00;              // 0x0000 (default 0.0f)
	float m_Param04;              // 0x0004 (default 1.0f)
	float m_Param08;              // 0x0008 (default 0.0f)
	float m_Param0C;              // 0x000C (default 1.2f)
	float m_Param10;              // 0x0010 (default 0.595f)
	float m_Param14;              // 0x0014 (default 1.0f)
	float m_Param18;              // 0x0018 (default 0.0f)
	float m_Param1C;              // 0x001C (default 1.0f)
	float m_MaskParam20;          // 0x0020 (default 0.8f)
	float m_ShaderRange;          // 0x0024 (default 0.4f; scaled *7.0f for shader range)
	float m_MaskStrength28;       // 0x0028 (default 1.0f)
	float m_MaskSoftness2C;       // 0x002C (default 1.0f)
	float m_Threshold30;          // 0x0030 (default 0.99f)
	float m_Param34;              // 0x0034 (default 1.0f)
	float m_Param38;              // 0x0038 (default 0.1f)
	float m_Param3C;              // 0x003C (default 0.1f)
	float m_BlendMin40;           // 0x0040 (default 0.125f)
	float m_BlendMax44;           // 0x0044 (default 1.0f)
	std::uint8_t m_EnableMask48;  // 0x0048 (default 1)
	char pad_0049[0x17];          // 0x0049
	float m_GlossScale60;         // 0x0060
	char pad_0064[0x08];          // 0x0064
	float m_AnimSpeedScale6C;     // 0x006C (default 4.0f)
};
static_assert(offsetof(CPuddleGlobals, m_ShaderRange) == 0x0024);
static_assert(offsetof(CPuddleGlobals, m_MaskStrength28) == 0x0028);
static_assert(offsetof(CPuddleGlobals, m_Threshold30) == 0x0030);
static_assert(offsetof(CPuddleGlobals, m_BlendMax44) == 0x0044);
static_assert(offsetof(CPuddleGlobals, m_EnableMask48) == 0x0048);
static_assert(offsetof(CPuddleGlobals, m_AnimSpeedScale6C) == 0x006C);
