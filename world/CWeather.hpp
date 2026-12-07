#pragma once

#include "../rage/vector.hpp"
#include <cstddef>
#include <cstdint>

class CWeatherTypeTunings
{
public:
	float m_Reserved00;     // 0x0000
	float m_Sun;            // 0x0004
	float m_WindMin;        // 0x0008
	float m_WindMax;        // 0x000C
	float m_WindBaseSpeed;  // 0x0010
	float m_WindGusts;      // 0x0014
	float m_Rain;           // 0x0018
	float m_Snow;           // 0x001C
	float m_Wetness;        // 0x0020
	float m_Fog;            // 0x0024
	char pad_0028[0x08];    // 0x0028
	std::int8_t m_DropType; // 0x0030
};
static_assert(offsetof(CWeatherTypeTunings, m_Sun) == 0x04);
static_assert(offsetof(CWeatherTypeTunings, m_Rain) == 0x18);
static_assert(offsetof(CWeatherTypeTunings, m_DropType) == 0x30);

class CWeatherType
{
public:
	std::uint32_t m_Hash;             // 0x0000
	char pad_0004[0x24];              // 0x0004
	CWeatherTypeTunings* m_Tunings;   // 0x0028
	char pad_0030[0x08];              // 0x0030
};
static_assert(sizeof(CWeatherType) == 0x38);
static_assert(offsetof(CWeatherType, m_Tunings) == 0x28);

class CWeather
{
public:
	std::uint32_t m_NumTypes;              // 0x0000
	char pad_0004[0x34];                   // 0x0004
	CWeatherType* m_Types;                 // 0x0038
	char pad_0040[0x14];                   // 0x0040
	std::uint32_t m_NumRemaps;             // 0x0054
	std::uint64_t* m_Remaps;               // 0x0058
	char pad_0060[0x264];                  // 0x0060
	float m_CycleTime;                     // 0x02C4
	char pad_02C8[0x08];                   // 0x02C8
	std::uint32_t m_TransitionRemainingMs; // 0x02D0
	char pad_02D4[0x3C];                   // 0x02D4
	std::int32_t m_PrevTypeIndex;          // 0x0310
	std::int32_t m_NextTypeIndex;          // 0x0314
	float m_Interp;                        // 0x0318
	char pad_031C[0x10];                   // 0x031C
	std::uint8_t m_OverriddenInNetwork;    // 0x032C
	char pad_032D[0x03];                   // 0x032D
	std::int32_t m_ForceOverTimeTypeIndex; // 0x0330
	float m_ForceOverTimeTotal;            // 0x0334
	float m_ForceOverTimeLeft;             // 0x0338
	float m_ForceOverTimeInterp;           // 0x033C
	char pad_0340[0x08];                   // 0x0340
	float m_TransitionTime;                // 0x0348
	std::int32_t m_ForceTypeIndex;         // 0x034C
	std::uint8_t m_WeatherFrozen;          // 0x0350
	char pad_0351[0x2F];                   // 0x0351
	float m_Sun;                           // 0x0380
	float m_Rain;                          // 0x0384
	float m_Snow;                          // 0x0388
	float m_WindInterp;                    // 0x038C
	float m_SnowMist;                      // 0x0390
	float m_Wetness;                       // 0x0394
	float m_Fog;                           // 0x0398
	float m_WetnessRateScale;              // 0x039C
	float m_RoadWetnessRaw;                // 0x03A0
	float m_RoadWetnessRatio;              // 0x03A4
	float m_RoadWetness;                   // 0x03A8 (clamped 0..1 surface/road wetness)
	float m_PuddleDepthRaw;                // 0x03AC
	float m_PuddleLevel;                   // 0x03B0 (clamped puddle pool level)
	float m_RoadPuddleGloss;               // 0x03B4 (secondary wetness / mirror gloss)
	char pad_03B8[0x1CC];                  // 0x03B8
	float m_OverrideRain;                  // 0x0584
	float m_OverrideSnow;                  // 0x0588
	float m_OverrideSnowMist;              // 0x058C
	float m_OverrideRoadWetness;           // 0x0590 (< 0.0f = off)
	float m_OverridePuddleDepth;           // 0x0594 (< 0.0f = off)
	std::int32_t m_OverrideCloudType;      // 0x0598

	void ForceWeatherNow(std::int32_t index, bool freeze = false) noexcept
	{
		if (index < 0 || static_cast<std::uint32_t>(index) >= m_NumTypes)
			return;
		m_PrevTypeIndex = index;
		m_NextTypeIndex = index;
		m_Interp = 0.0f;
		m_ForceOverTimeTypeIndex = -1;
		m_ForceTypeIndex = index;
		m_WeatherFrozen = freeze ? 1 : 0;
	}

	void ClearForceWeather() noexcept
	{
		m_ForceTypeIndex = -1;
		m_ForceOverTimeTypeIndex = -1;
		m_WeatherFrozen = 0;
	}
};

static_assert(offsetof(CWeather, m_Types) == 0x38);
static_assert(offsetof(CWeather, m_PrevTypeIndex) == 0x310);
static_assert(offsetof(CWeather, m_NextTypeIndex) == 0x314);
static_assert(offsetof(CWeather, m_ForceTypeIndex) == 0x34C);
static_assert(offsetof(CWeather, m_WeatherFrozen) == 0x350);
static_assert(offsetof(CWeather, m_Rain) == 0x384);
static_assert(offsetof(CWeather, m_RoadWetness) == 0x3A8);
static_assert(offsetof(CWeather, m_PuddleLevel) == 0x3B0);
static_assert(offsetof(CWeather, m_RoadPuddleGloss) == 0x3B4);
static_assert(offsetof(CWeather, m_OverrideRain) == 0x584);
static_assert(offsetof(CWeather, m_OverrideRoadWetness) == 0x590);
static_assert(offsetof(CWeather, m_OverridePuddleDepth) == 0x594);

class alignas(16) CWind
{
public:
	float m_BaseSpeed;                    // 0x0000
	float m_Direction;                    // 0x0004
	float m_GustsSpeed;                   // 0x0008
	char pad_000C[0x54];                  // 0x000C
	float m_OverrideMinSpeed;             // 0x0060
	float m_OverrideMaxSpeed;             // 0x0064
	std::uint8_t m_EnableMinSpeedOverride;// 0x0068
	std::uint8_t m_EnableMaxSpeedOverride;// 0x0069
	char pad_006A[0x06];                  // 0x006A
	rage::vector4 m_OverrideDirection;    // 0x0070
	std::uint8_t m_EnableDirOverride;     // 0x0080

	void SetWindSpeedOverride(float speed) noexcept
	{
		if (speed < 0.0f)
		{
			m_EnableMinSpeedOverride = 0;
			m_EnableMaxSpeedOverride = 0;
			m_OverrideMinSpeed = 0.0f;
			m_OverrideMaxSpeed = 0.0f;
			return;
		}
		m_BaseSpeed = speed;
		m_OverrideMinSpeed = speed;
		m_OverrideMaxSpeed = speed;
		m_EnableMinSpeedOverride = 1;
		m_EnableMaxSpeedOverride = 1;
	}
};

static_assert(offsetof(CWind, m_Direction) == 0x04);
static_assert(offsetof(CWind, m_OverrideMinSpeed) == 0x60);
static_assert(offsetof(CWind, m_EnableMinSpeedOverride) == 0x68);
static_assert(offsetof(CWind, m_OverrideDirection) == 0x70);
static_assert(offsetof(CWind, m_EnableDirOverride) == 0x80);

class alignas(16) CGlobalWindState
{
public:
	float m_DirX;  // 0x0000
	float m_DirY;  // 0x0004
	float m_DirZ;  // 0x0008
	float m_Speed; // 0x000C
};
static_assert(sizeof(CGlobalWindState) == 0x10);

class CClock
{
public:
	std::int32_t m_Year;    // 0x0000
	std::int32_t m_Month;   // 0x0004
	char pad_0008[0x08];    // 0x0008
	std::int32_t m_Day;     // 0x0010
	std::int32_t m_Hours;   // 0x0014
	std::int32_t m_Minutes; // 0x0018
	std::int32_t m_Seconds; // 0x001C
};

static_assert(offsetof(CClock, m_Day) == 0x10);
static_assert(offsetof(CClock, m_Hours) == 0x14);
static_assert(offsetof(CClock, m_Minutes) == 0x18);
static_assert(offsetof(CClock, m_Seconds) == 0x1C);

