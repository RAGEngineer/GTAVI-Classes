#pragma once

#include "../rage/vector.hpp"
#include <cstddef>
#include <cstdint>

namespace rage
{
	struct alignas(16) SkyAtmospherePreset
	{
		rage::vector4 m_Params0;      // 0x0000
		rage::vector4 m_Params1;      // 0x0010
		rage::vector4 m_ZenithParams; // 0x0020
		rage::vector4 m_Params3;      // 0x0030
		rage::vector4 m_Params4;      // 0x0040
		rage::vector4 m_Params5;      // 0x0050
		rage::vector4 m_Params6;      // 0x0060
		rage::vector4 m_Params7;      // 0x0070
		float m_TailScalar{};         // 0x0080
		char m_Pad84[0x0C]{};         // 0x0084
	};
	static_assert(sizeof(SkyAtmospherePreset) == 0x90);
}

class alignas(16) CSkyScattering
{
public:
	char pad_0000[0x01];                  // 0x0000
	std::uint8_t m_EnableSunInscatter;    // 0x0001
	std::uint8_t m_EnableMoonInscatter;   // 0x0002
	char pad_0003[0x02];                  // 0x0003
	std::uint8_t m_UpdateFromTimeCycle;   // 0x0005 (0 = freeze/override)
	char pad_0006[0x02];                  // 0x0006
	float m_AmbientScatterVec[3];         // 0x0008
	float m_SolarExposureScale;           // 0x0014
	float m_AirScatterDensity;            // 0x0018
	float m_ScatteringPad1C;              // 0x001C
	float m_RayleighScalar;               // 0x0020
	float m_RayleighBoost;                // 0x0024
	char pad_0028[0x08];                  // 0x0028
	rage::vector4 m_RayleighColor;        // 0x0030
	float m_MieScalar;                    // 0x0040
	float m_MieBoost;                     // 0x0044
	char pad_0048[0x08];                  // 0x0048
	rage::vector4 m_MieColor;             // 0x0050
	float m_OzoneScalar;                  // 0x0060
	float m_OzoneBoost;                   // 0x0064
	char pad_0068[0x08];                  // 0x0068
	rage::vector4 m_OzoneAbsorptionColor; // 0x0070
	float m_MultiScatterScalar;           // 0x0080
	float m_MultiScatterBoost;            // 0x0084
	char pad_0088[0x08];                  // 0x0088
	rage::vector4 m_MultiScatterColor;    // 0x0090
	char pad_00A0[0x40];                  // 0x00A0
	rage::vector4 m_AtmosphereHeight;     // 0x00E0
	char pad_00F0[0x10];                  // 0x00F0
	float m_UniformSunRadiance;           // 0x0100
	char pad_0104[0x10];                  // 0x0104
	float m_UniformRayleighRGB[3];        // 0x0114
	float m_UniformRayleighTail;          // 0x0120
	float m_UniformMieRGB[3];             // 0x0124
	float m_UniformMieTail;               // 0x0130
	char pad_0134[0x0C];                  // 0x0134
	float m_UniformOzoneRGB[3];           // 0x0140
	char pad_014C[0x18];                  // 0x014C
	float m_UniformMultiScatterRGB[3];    // 0x0164
	float m_UniformSunDirAndFlag[4];      // 0x0170 ([3] = enableSun)
	float m_UniformMoonDirAndFlag[4];     // 0x0180 ([3] = enableMoon)
	float m_DensityAndHeightFog[19];      // 0x0190

	void SetRayleighColor(float r, float g, float b, float boost = 1.0f) noexcept
	{
		m_RayleighColor = { r, g, b, 1.0f };
		m_RayleighScalar = 1.0f;
		m_RayleighBoost = boost;
		m_UniformRayleighRGB[0] = r * boost;
		m_UniformRayleighRGB[1] = g * boost;
		m_UniformRayleighRGB[2] = b * boost;
	}

	void SetMieColor(float r, float g, float b, float boost = 1.0f) noexcept
	{
		m_MieColor = { r, g, b, 1.0f };
		m_MieScalar = 1.0f;
		m_MieBoost = boost;
		m_UniformMieRGB[0] = r * boost;
		m_UniformMieRGB[1] = g * boost;
		m_UniformMieRGB[2] = b * boost;
	}

	void SetOzoneColor(float r, float g, float b, float boost = 1.0f) noexcept
	{
		m_OzoneAbsorptionColor = { r, g, b, 1.0f };
		m_OzoneScalar = 1.0f;
		m_OzoneBoost = boost;
		m_UniformOzoneRGB[0] = r * boost;
		m_UniformOzoneRGB[1] = g * boost;
		m_UniformOzoneRGB[2] = b * boost;
	}

	void SetMultiScatterColor(float r, float g, float b, float boost = 1.0f) noexcept
	{
		m_MultiScatterColor = { r, g, b, 1.0f };
		m_MultiScatterScalar = 1.0f;
		m_MultiScatterBoost = boost;
		m_UniformMultiScatterRGB[0] = r * boost;
		m_UniformMultiScatterRGB[1] = g * boost;
		m_UniformMultiScatterRGB[2] = b * boost;
	}
};

static_assert(offsetof(CSkyScattering, m_EnableSunInscatter) == 0x01);
static_assert(offsetof(CSkyScattering, m_EnableMoonInscatter) == 0x02);
static_assert(offsetof(CSkyScattering, m_UpdateFromTimeCycle) == 0x05);
static_assert(offsetof(CSkyScattering, m_SolarExposureScale) == 0x14);
static_assert(offsetof(CSkyScattering, m_RayleighColor) == 0x30);
static_assert(offsetof(CSkyScattering, m_MieColor) == 0x50);
static_assert(offsetof(CSkyScattering, m_OzoneAbsorptionColor) == 0x70);
static_assert(offsetof(CSkyScattering, m_MultiScatterColor) == 0x90);
static_assert(offsetof(CSkyScattering, m_UniformRayleighRGB) == 0x114);
static_assert(offsetof(CSkyScattering, m_UniformOzoneRGB) == 0x140);
static_assert(offsetof(CSkyScattering, m_UniformMultiScatterRGB) == 0x164);

class alignas(16) CSkyCloudParams
{
public:
	char pad_0000[0x0C];                    // 0x0000
	float m_CloudIntensity;                 // 0x000C
	float m_CloudRimFactor;                 // 0x0010
	char pad_0014[0x1C];                    // 0x0014
	float m_StarfieldMask;                  // 0x0030
	char pad_0034[0x0C];                    // 0x0034
	rage::vector4 m_StarsCloudColorScaled;  // 0x0040
	float m_StarsCloudParam;                // 0x0050
	char pad_0054[0x0C];                    // 0x0054
	rage::vector4 m_StarsDenseColorScaled;  // 0x0060
	float m_StarsDenseParam;                // 0x0070
	char pad_0074[0x0C];                    // 0x0074
	rage::vector4 m_StarsSparseColorScaled; // 0x0080
	float m_StarsFrequency;                 // 0x0090
	float m_SkyRenderScaleA;                // 0x0094
	float m_SkyRenderScaleB;                // 0x0098
	float m_SkyRenderScaleC;                // 0x009C
	float m_SkyInvScaleA;                   // 0x00A0
	float m_SkyInvScaleB;                   // 0x00A4
	float m_SkyConstC;                      // 0x00A8
	float m_CloudDetailScaleA;              // 0x00AC
	float m_CloudDetailScaleB;              // 0x00B0
	char pad_00B4[0x0C];                    // 0x00B4
	rage::vector4 m_StarsCloudColor;        // 0x00C0
	float m_StarsCloudIntensityMax;         // 0x00D0
	float m_StarsCloudIntensityMin;         // 0x00D4
	char pad_00D8[0x08];                    // 0x00D8
	rage::vector4 m_StarsDenseColor;        // 0x00E0
	float m_StarsDenseIntensityMax;         // 0x00F0
	float m_StarsDenseIntensityMin;         // 0x00F4
	char pad_00F8[0x08];                    // 0x00F8
	rage::vector4 m_StarsSparseColor;       // 0x0100
	float m_StarsSparseIntensityMax;        // 0x0110
	float m_StarsSparseIntensityMin;        // 0x0114
	float m_NightBlendMin;                  // 0x0118
	float m_NightBlendMax;                  // 0x011C
	float m_CloudSpeedFactor;               // 0x0120
	float m_CloudDensityFactorA;            // 0x0124
	float m_CloudDensityFactorB;            // 0x0128
	float m_StarTuningParams[4];            // 0x012C
	std::uint32_t m_StarTuningFlags[2];     // 0x013C
	char pad_0144[0x0C];                    // 0x0144
	rage::vector4 m_StarsGalaxyAxis;        // 0x0150
	rage::vector4 m_StarsNorthAxis;         // 0x0160
	std::uint8_t m_StarsFeatureEnabled;     // 0x0170
	char pad_0171[0x03];                    // 0x0171
	float m_StarsMiscParams[3];             // 0x0174
};

static_assert(offsetof(CSkyCloudParams, m_CloudIntensity) == 0x00C);
static_assert(offsetof(CSkyCloudParams, m_StarfieldMask) == 0x030);
static_assert(offsetof(CSkyCloudParams, m_StarsCloudColorScaled) == 0x040);
static_assert(offsetof(CSkyCloudParams, m_StarsDenseColorScaled) == 0x060);
static_assert(offsetof(CSkyCloudParams, m_StarsSparseColorScaled) == 0x080);
static_assert(offsetof(CSkyCloudParams, m_StarsFrequency) == 0x090);
static_assert(offsetof(CSkyCloudParams, m_StarsCloudColor) == 0x0C0);
static_assert(offsetof(CSkyCloudParams, m_StarsDenseColor) == 0x0E0);
static_assert(offsetof(CSkyCloudParams, m_StarsSparseColor) == 0x100);
static_assert(offsetof(CSkyCloudParams, m_StarsGalaxyAxis) == 0x150);
static_assert(offsetof(CSkyCloudParams, m_StarsNorthAxis) == 0x160);

class alignas(16) CSky
{
public:
	rage::vector4 m_SunDirection;           // 0x0000
	float m_SunDiscSize;                    // 0x0010
	char pad_0014[0x0C];                    // 0x0014
	rage::vector4 m_SunLightColor;          // 0x0020
	float m_SunIntensityMult;               // 0x0030
	float m_SunIntensityScale;              // 0x0034
	float m_MoonIntensityMult;              // 0x0038
	float m_MoonIntensityScale;             // 0x003C
	float m_SkyHdr;                         // 0x0040
	float m_HorizonScatterScale;            // 0x0044
	float m_SkyPlaneBlendFactor;            // 0x0048
	float m_Reserved4C;                     // 0x004C
	float m_StarfieldIntensity;             // 0x0050
	char pad_0054[0x0C];                    // 0x0054
	rage::vector4 m_SunScatteringParams;    // 0x0060
	rage::vector4 m_SunPhaseParams;         // 0x0070
	rage::vector4 m_MoonScatteringParams;   // 0x0080
	rage::vector4 m_CloudFogColorParams;    // 0x0090
	float m_CloudFogIntensity;              // 0x00A0
	char pad_00A4[0x1C];                    // 0x00A4
	rage::vector4 m_SunDiscColor;           // 0x00C0
	rage::vector4 m_CombinedSkyLightColor;  // 0x00D0
	char pad_00E0[0x08];                    // 0x00E0
	float m_MoonPhaseScalar;                // 0x00E8
	char pad_00EC[0x04];                    // 0x00EC
	rage::vector4 m_MoonColor;              // 0x00F0
	float m_MoonDiscSize;                   // 0x0100
	char pad_0104[0x0C];                    // 0x0104
	rage::vector4 m_SunMoonBlendDirection;  // 0x0110
	rage::vector4 m_MoonDirection;          // 0x0120
	float m_MoonSunDot;                     // 0x0130
	char pad_0134[0x0C];                    // 0x0134
	rage::vector4 m_DominantLightDirection; // 0x0140
	float m_DominantLightIntensity;         // 0x0150
	char pad_0154[0x0C];                    // 0x0154
	rage::vector4 m_DominantScatterParams;  // 0x0160
	char pad_0170[0x30];                    // 0x0170
	rage::vector4 m_OvercastDirection;      // 0x01A0
	char pad_01B0[0x20];                    // 0x01B0
	void* m_CloudSystemPtr;                 // 0x01D0
	char pad_01D8[0x160];                   // 0x01D8
	void* m_SkyEffectPtr;                   // 0x0338
	char pad_0340[0x30];                    // 0x0340
	rage::vector4 m_StarsBaseAmbientGalaxy; // 0x0370
	rage::vector4 m_StarsBaseAmbient;       // 0x0380
	rage::SkyAtmospherePreset m_Presets[1]; // 0x0390
};

static_assert(offsetof(CSky, m_SunDirection) == 0x000);
static_assert(offsetof(CSky, m_SunDiscSize) == 0x010);
static_assert(offsetof(CSky, m_SunLightColor) == 0x020);
static_assert(offsetof(CSky, m_SunIntensityMult) == 0x030);
static_assert(offsetof(CSky, m_SkyHdr) == 0x040);
static_assert(offsetof(CSky, m_StarfieldIntensity) == 0x050);
static_assert(offsetof(CSky, m_SunScatteringParams) == 0x060);
static_assert(offsetof(CSky, m_MoonScatteringParams) == 0x080);
static_assert(offsetof(CSky, m_SunDiscColor) == 0x0C0);
static_assert(offsetof(CSky, m_CombinedSkyLightColor) == 0x0D0);
static_assert(offsetof(CSky, m_MoonColor) == 0x0F0);
static_assert(offsetof(CSky, m_MoonDiscSize) == 0x100);
static_assert(offsetof(CSky, m_MoonDirection) == 0x120);
static_assert(offsetof(CSky, m_DominantLightDirection) == 0x140);
static_assert(offsetof(CSky, m_OvercastDirection) == 0x1A0);
static_assert(offsetof(CSky, m_CloudSystemPtr) == 0x1D0);
static_assert(offsetof(CSky, m_StarsBaseAmbientGalaxy) == 0x370);
static_assert(offsetof(CSky, m_StarsBaseAmbient) == 0x380);
static_assert(offsetof(CSky, m_Presets) == 0x390);

class CCloudHatState
{
public:
	std::uint32_t m_Capacity;       // 0x0000
	std::uint32_t m_ActiveCount;    // 0x0004
	std::int32_t* m_ActiveIndices;  // 0x0008
};
static_assert(offsetof(CCloudHatState, m_ActiveIndices) == 0x08);
