#pragma once

#include "../rage/vector.hpp"
#include <cstddef>
#include <cstdint>

namespace TimeCycleVar
{
	inline constexpr int kVarCount = 1407; // 0x57F

	inline constexpr int LightDirColR = 0;
	inline constexpr int LightDirColG = 1;
	inline constexpr int LightDirColB = 2;
	inline constexpr int LightDirMult = 3;
	inline constexpr int LightDirectionOverride = 13;
	inline constexpr int LightDirectionOverrideOverridesSun = 14;
	inline constexpr int SunDirectionX = 20;
	inline constexpr int SunDirectionY = 21;
	inline constexpr int SunDirectionZ = 22;
	inline constexpr int MoonDirectionX = 23;
	inline constexpr int MoonDirectionY = 24;
	inline constexpr int MoonDirectionZ = 25;

	inline constexpr int SkySunScatteringBase = 44;
	inline constexpr int SkySunDiscColorSlot = 72;
	inline constexpr int SkySunHdrSlot = 74;
	inline constexpr int SkySunDiscSizeLive = 76;    // -> CSky::m_SunDiscSize
	inline constexpr int SkyStarfieldScaleSlot = 83; // -> CSky::m_StarfieldIntensity
	inline constexpr int SkyMoonColorSlotR = 84;     // -> CSky::m_MoonColor.x
	inline constexpr int SkyMoonColorSlotG = 85;     // -> CSky::m_MoonColor.y
	inline constexpr int SkyMoonColorSlotB = 86;     // -> CSky::m_MoonColor.z
	inline constexpr int SkyMoonDiscSizeLive = 87;   // -> CSky::m_MoonDiscSize
	inline constexpr int SkyMoonPhaseLive = 88;      // -> CSky::m_MoonPhaseScalar
	inline constexpr int SkyStarsMaskSlot = 89;      // -> CSkyCloudParams::m_StarfieldMask
	inline constexpr int SkyStarsBlendA = 90;
	inline constexpr int SkyStarsBlendB = 91;
	inline constexpr int SkyStarsCloudMult = 92;
	inline constexpr int SkyStarsDenseMult = 93;
	inline constexpr int SkyStarsSparseMult = 94;

	inline constexpr int SkySunDirLiveX = 1029;      // -> CSky::m_SunDirection
	inline constexpr int SkyMoonDirLiveX = 1033;     // -> CSky::m_MoonDirection
	inline constexpr int SkySunAltitude = 1051;
	inline constexpr int SkyMoonAltitude = 1052;
	inline constexpr int SkyNightBlend = 1053;

	inline constexpr int WindSpeedMult = 1105;
	inline constexpr int VfxLightningMult = 1142;
	inline constexpr int NoWeatherFx = 1206;
	inline constexpr int NoGpuFx = 1207;
	inline constexpr int NoRain = 1208;
	inline constexpr int FarClip = 1329;
}

#pragma pack(push, 1)
struct CTimeCycleVarInfo
{
	std::uint32_t m_Index;
	std::uint32_t m_Hash;
	float m_DefaultValue;
	std::uint32_t m_GroupFlags;
	std::uint32_t m_Flags;
	std::uint32_t m_BlendMode;
};
static_assert(sizeof(CTimeCycleVarInfo) == 0x18);

struct CTimeCycleVarOverride
{
	std::int32_t m_VarIndex;
	float m_Value;
	std::uint8_t m_LerpFlag;
	std::uint8_t m_Pad[3];
};
static_assert(sizeof(CTimeCycleVarOverride) == 0x0C);
#pragma pack(pop)

class CTimeCycleKeyframe
{
public:
	float m_Vars[TimeCycleVar::kVarCount];

	float GetVar(int idx) const noexcept
	{
		return (idx >= 0 && idx < TimeCycleVar::kVarCount) ? m_Vars[idx] : 0.0f;
	}

	void SetVar(int idx, float val) noexcept
	{
		if (idx >= 0 && idx < TimeCycleVar::kVarCount)
			m_Vars[idx] = val;
	}

	void SetVec3(int idx, const rage::vector3& v) noexcept
	{
		if (idx >= 0 && idx + 2 < TimeCycleVar::kVarCount)
		{
			m_Vars[idx + 0] = v.x;
			m_Vars[idx + 1] = v.y;
			m_Vars[idx + 2] = v.z;
		}
	}
};

static_assert(sizeof(CTimeCycleKeyframe) == 0x15FC);

class CTimeCycle
{
public:
	char pad_0000[0x1850];                         // 0x0000
	std::uint32_t m_NumVarOverrides;               // 0x1850
	CTimeCycleVarOverride m_VarOverrides[128];     // 0x1854
	std::uint32_t m_NumCachedOverrides;            // 0x1E54
	CTimeCycleVarOverride m_CachedOverrides[128];  // 0x1E58
	std::uint32_t pad_2458[4];                     // 0x2458
	std::uint32_t m_OverrideBucketCount;           // 0x2468
	std::uint32_t m_OverrideItemCount;             // 0x246C
	void* m_OverrideBuckets;                       // 0x2470
	char pad_2478[0x08];                           // 0x2478
	CTimeCycleKeyframe m_CurrentKeyframe;          // 0x2480

	CTimeCycleKeyframe& GetRenderKeyframe0() noexcept
	{
		return *reinterpret_cast<CTimeCycleKeyframe*>(reinterpret_cast<std::uint8_t*>(this) + 0x2A7C);
	}

	CTimeCycleKeyframe& GetRenderKeyframe1() noexcept
	{
		return *reinterpret_cast<CTimeCycleKeyframe*>(reinterpret_cast<std::uint8_t*>(this) + 0x413C);
	}

	std::uint8_t& UseModifierOverrides() noexcept
	{
		return *reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(this) + 0x5240);
	}

	std::int32_t& ModifierIndex() noexcept
	{
		return *reinterpret_cast<std::int32_t*>(reinterpret_cast<std::uint8_t*>(this) + 0x5244);
	}

	float& ModifierStrength() noexcept
	{
		return *reinterpret_cast<float*>(reinterpret_cast<std::uint8_t*>(this) + 0x5248);
	}
};

static_assert(offsetof(CTimeCycle, m_NumVarOverrides) == 0x1850);
static_assert(offsetof(CTimeCycle, m_VarOverrides) == 0x1854);
static_assert(offsetof(CTimeCycle, m_NumCachedOverrides) == 0x1E54);
static_assert(offsetof(CTimeCycle, m_OverrideBucketCount) == 0x2468);
static_assert(offsetof(CTimeCycle, m_CurrentKeyframe) == 0x2480);
