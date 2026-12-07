#pragma once

#include "../rage/vector.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>

enum eCoronaFlags : std::uint16_t
{
	CORONA_DONT_REFLECT           = (1 << 0),
	CORONA_HAS_DIRECTION          = (1 << 1),
	CORONA_DONT_RENDER_UNDERWATER = (1 << 2),
	CORONA_ONLY_IN_REFLECTION     = (1 << 3),
	CORONA_DONT_RENDER_FLARE      = (1 << 4),
	CORONA_FADEOFF_DIR_MULT       = (1 << 5),
	CORONA_FROM_LOD_LIGHT         = (1 << 6),
	CORONA_DONT_ROTATE            = (1 << 7),
	CORONA_DONT_RAMP_UP           = (1 << 8),
	CORONA_FLAGS_MASK             = 0xFFFFu
};

struct alignas(16) Corona_t
{
	static constexpr std::uint32_t kDirConeOuterShift = 16u;
	static constexpr std::uint32_t kDirConeInnerShift = 24u;

	float m_Pos[3];                       // 0x0000
	std::uint32_t m_PackedFlagsAndCones;  // 0x000C (bits 0..15 flags, 16..23 outer cone, 24..31 inner cone)
	float m_Dir[3];                       // 0x0010
	float m_DirViewThreshold;             // 0x001C
	float m_Size;                         // 0x0020
	std::uint32_t m_Color;                // 0x0024 (R | (G << 8) | (B << 16) | (A << 24))
	float m_Intensity;                    // 0x0028
	float m_ZBias;                        // 0x002C
	float m_Field0030;                    // 0x0030
	std::uint32_t m_Field0034;            // 0x0034
	std::uint32_t m_Field0038;            // 0x0038
	std::uint32_t m_Field003C_Lo;         // 0x003C (unaligned qword stored by Register)
	std::uint32_t m_Field0040_Hi;         // 0x0040
	char m_Pad0044[0x0C];                 // 0x0044

	[[nodiscard]] std::uint16_t GetFlags() const noexcept
	{
		return static_cast<std::uint16_t>(m_PackedFlagsAndCones & CORONA_FLAGS_MASK);
	}

	void SetFlags(std::uint16_t flags) noexcept
	{
		m_PackedFlagsAndCones = (m_PackedFlagsAndCones & ~static_cast<std::uint32_t>(CORONA_FLAGS_MASK)) | flags;
	}

	[[nodiscard]] bool IsFlagSet(std::uint16_t flag) const noexcept
	{
		return (GetFlags() & flag) != 0u;
	}

	void GetRGBA(std::uint8_t& r, std::uint8_t& g, std::uint8_t& b, std::uint8_t& a) const noexcept
	{
		r = static_cast<std::uint8_t>(m_Color & 0xFFu);
		g = static_cast<std::uint8_t>((m_Color >> 8) & 0xFFu);
		b = static_cast<std::uint8_t>((m_Color >> 16) & 0xFFu);
		a = static_cast<std::uint8_t>((m_Color >> 24) & 0xFFu);
	}

	void SetRGBA(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a) noexcept
	{
		m_Color = static_cast<std::uint32_t>(r)
			| (static_cast<std::uint32_t>(g) << 8)
			| (static_cast<std::uint32_t>(b) << 16)
			| (static_cast<std::uint32_t>(a) << 24);
	}
};
static_assert(sizeof(Corona_t) == 0x50);
static_assert(offsetof(Corona_t, m_PackedFlagsAndCones) == 0x0C);
static_assert(offsetof(Corona_t, m_DirViewThreshold) == 0x1C);
static_assert(offsetof(Corona_t, m_Size) == 0x20);
static_assert(offsetof(Corona_t, m_Color) == 0x24);
static_assert(offsetof(Corona_t, m_Intensity) == 0x28);
static_assert(offsetof(Corona_t, m_ZBias) == 0x2C);

struct alignas(16) CoronaRenderProperties_t
{
	rage::vector4 m_Pos;           // 0x0000
	float m_Size;                  // 0x0010
	float m_Intensity;             // 0x0014
	std::uint8_t m_RenderFlare;    // 0x0018
	std::uint8_t m_DontRotate;     // 0x0019
	std::uint16_t m_RegisterIndex; // 0x001A
	float m_RotationBlend;         // 0x001C
};
static_assert(sizeof(CoronaRenderProperties_t) == 0x20);
static_assert(offsetof(CoronaRenderProperties_t, m_Size) == 0x10);
static_assert(offsetof(CoronaRenderProperties_t, m_Intensity) == 0x14);
static_assert(offsetof(CoronaRenderProperties_t, m_RegisterIndex) == 0x1A);

struct CoronaRenderInfos_t
{
	Corona_t* m_Coronas;              // 0x0000 (0x149164078)
	std::int32_t m_NumCoronas;        // 0x0008 (0x149164080)
	float m_Rotation[2];              // 0x000C (0x149164084)
	std::uint32_t m_Pad0014;          // 0x0014
	std::int32_t m_RenderInFlight;    // 0x0018 (0x149164090)
	std::uint32_t m_Pad001C;          // 0x001C
	void* m_VertexDecl;               // 0x0020 (0x149164098)
};
static_assert(offsetof(CoronaRenderInfos_t, m_NumCoronas) == 0x08);
static_assert(offsetof(CoronaRenderInfos_t, m_Rotation) == 0x0C);
static_assert(offsetof(CoronaRenderInfos_t, m_RenderInFlight) == 0x18);
static_assert(offsetof(CoronaRenderInfos_t, m_VertexDecl) == 0x20);

// Global CCoronas state & visual settings (0x149FD6200..0x149FD62EF in vox.exe)
class CCoronasGlobals
{
public:
	void* m_TexCoronaDiffuse;              // 0x0000
	void* m_TexCoronaAux1;                 // 0x0008
	void* m_TexCoronaAux2;                 // 0x0010
	void* m_CoronaShader;                  // 0x0018
	std::uint8_t m_Techniques[5];          // 0x0020
	std::uint8_t m_Pad0025;                // 0x0025
	std::uint16_t m_ShaderVars[6];         // 0x0026
	std::uint8_t m_NearFadeEnable;         // 0x0032
	std::uint8_t m_Flag0033;               // 0x0033
	std::uint8_t m_Flag0034;               // 0x0034
	std::uint8_t m_NearFadeForceFlag;      // 0x0035
	std::uint8_t m_FarFadeEnable;          // 0x0036
	std::uint8_t m_Pad0037;                // 0x0037
	float m_NearFadeMin;                   // 0x0038
	float m_SecondaryIntensityScale;       // 0x003C
	float m_SecondaryMult;                 // 0x0040
	float m_NearFadeScale;                 // 0x0044
	float m_ExtraScale;                    // 0x0048
	float m_ExtraParam;                    // 0x004C
	std::uint8_t m_Flag0050;               // 0x0050
	char m_Pad0051[3];                     // 0x0051
	float m_CosHalfConeAngle;              // 0x0054
	std::uint8_t m_Flag0058;               // 0x0058
	char m_Pad0059[3];                     // 0x0059
	float m_SizeScaleGlobal;               // 0x005C (misc.coronas.sizeScaleGlobal)
	float m_IntensityScaleGlobal;          // 0x0060 (misc.coronas.intensityScaleGlobal)
	float m_SizeScaleParaboloid;           // 0x0064
	float m_ZBiasMultiplier;               // 0x0068 (misc.coronas.zBiasMultiplier)
	float m_ZBiasDistanceNear;             // 0x006C (misc.coronas.zBiasDistanceNear)
	float m_ZBiasDistanceFar;              // 0x0070 (misc.coronas.zBiasDistanceFar)
	float m_ZBiasMin;                      // 0x0074 (misc.coronas.zBias.min)
	float m_ZBiasMax;                      // 0x0078 (misc.coronas.zBias.max)
	float m_ZBiasAdditionalWater;          // 0x007C
	float m_ZBiasAdditionalMirror;         // 0x0080 (misc.coronas.zBias.additionalBias.MirrorReflection)
	float m_ZBiasAdditionalEnv;            // 0x0084 (misc.coronas.zBias.additionalBias.EnvReflection)
	float m_OcclusionSizeScale;            // 0x0088 (misc.coronas.occlusionSizeScale)
	float m_OcclusionSizeMax;              // 0x008C (misc.coronas.occlusionSizeMax)
	float m_DoNGCoronas;                   // 0x0090 (misc.coronas.m_doNGCoronas)
	float m_Rotation[2];                   // 0x0094
	float m_RotationSpeed[2];              // 0x009C (misc.coronas.m_rotationSpeed / RampedUp)
	float m_Layer1Multiplier;              // 0x00A4 (misc.coronas.m_layer1Muliplier)
	float m_Layer2Multiplier;              // 0x00A8 (misc.coronas.m_layer2Muliplier)
	float m_ScaleRampUp;                   // 0x00AC (misc.coronas.m_scaleRampUp)
	float m_ScaleRampUpAngle;              // 0x00B0 (misc.coronas.m_scaleRampUpAngle)
	float m_BaseValueR;                    // 0x00B4 (misc.coronas.baseValueR)
	float m_BaseValueG;                    // 0x00B8 (misc.coronas.baseValueG)
	float m_BaseValueB;                    // 0x00BC (misc.coronas.baseValueB)
	float m_DirMultFadeOffStart;           // 0x00C0 (misc.coronas.dir.mult.fadeoff.start)
	float m_DirMultFadeOffDist;            // 0x00C4 (misc.coronas.dir.mult.fadeoff.dist)
	float m_ScreenEdgeMinDistForFade;      // 0x00C8 (misc.coronas.screenEdgeMinDistForFade)
	float m_UnderwaterFadeDist;            // 0x00CC (misc.coronas.underwaterFadeDist)
	float m_FarFadeStart;                  // 0x00D0
	float m_FarFadeRange;                  // 0x00D4
	float m_FarFadeMinDist;                // 0x00D8
	float m_ZBiasRampNear;                 // 0x00DC
	float m_ZBiasRampFar;                  // 0x00E0
	float m_CosMaxConeAngle;               // 0x00E4
	float m_ExtraScalar00E8;               // 0x00E8
	std::uint8_t m_EnableOcclusion00EC;    // 0x00EC
	std::uint8_t m_EnableOcclusion00ED;    // 0x00ED
	std::uint8_t m_EnableOcclusion00EE;    // 0x00EE
	std::uint8_t m_Flag00EF;               // 0x00EF
};
static_assert(sizeof(CCoronasGlobals) == 0xF0);
static_assert(offsetof(CCoronasGlobals, m_SizeScaleGlobal) == 0x5C);
static_assert(offsetof(CCoronasGlobals, m_IntensityScaleGlobal) == 0x60);
static_assert(offsetof(CCoronasGlobals, m_ZBiasMultiplier) == 0x68);
static_assert(offsetof(CCoronasGlobals, m_OcclusionSizeScale) == 0x88);
static_assert(offsetof(CCoronasGlobals, m_DoNGCoronas) == 0x90);
static_assert(offsetof(CCoronasGlobals, m_Rotation) == 0x94);
static_assert(offsetof(CCoronasGlobals, m_RotationSpeed) == 0x9C);
static_assert(offsetof(CCoronasGlobals, m_Layer1Multiplier) == 0xA4);
static_assert(offsetof(CCoronasGlobals, m_ScaleRampUp) == 0xAC);
static_assert(offsetof(CCoronasGlobals, m_BaseValueR) == 0xB4);
static_assert(offsetof(CCoronasGlobals, m_BaseValueG) == 0xB8);
static_assert(offsetof(CCoronasGlobals, m_BaseValueB) == 0xBC);
static_assert(offsetof(CCoronasGlobals, m_ScreenEdgeMinDistForFade) == 0xC8);
static_assert(offsetof(CCoronasGlobals, m_UnderwaterFadeDist) == 0xCC);

// Lens Flares (lens_flares compute/postfx pass settings, 0x764 bytes in vox.exe)
#pragma pack(push, 4)
struct CLensFlareLayer
{
	std::uint8_t m_Enabled;       // 0x0000
	std::uint8_t m_Pad0001[3];    // 0x0001
	std::uint32_t m_Color;        // 0x0004 (R | (G << 8) | (B << 16) | (A << 24))
	float m_Intensity;            // 0x0008
	float m_WParam;               // 0x000C
	float m_Params[6];            // 0x0010

	void GetRGBA(std::uint8_t& r, std::uint8_t& g, std::uint8_t& b, std::uint8_t& a) const noexcept
	{
		r = static_cast<std::uint8_t>(m_Color & 0xFFu);
		g = static_cast<std::uint8_t>((m_Color >> 8) & 0xFFu);
		b = static_cast<std::uint8_t>((m_Color >> 16) & 0xFFu);
		a = static_cast<std::uint8_t>((m_Color >> 24) & 0xFFu);
	}

	void SetRGBA(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a = 255) noexcept
	{
		m_Color = static_cast<std::uint32_t>(r)
			| (static_cast<std::uint32_t>(g) << 8)
			| (static_cast<std::uint32_t>(b) << 16)
			| (static_cast<std::uint32_t>(a) << 24);
	}
};
static_assert(sizeof(CLensFlareLayer) == 0x28);

struct CLensFlareGhost
{
	std::uint8_t m_Enabled;       // 0x0000
	std::uint8_t m_Pad0001[3];    // 0x0001
	float m_PositionOffset;       // 0x0004
	float m_ScaleX;               // 0x0008
	float m_ScaleY;               // 0x000C
	std::uint32_t m_MaskCount;    // 0x0010
	float m_Intensity;            // 0x0014
	std::uint32_t m_Color;        // 0x0018 (R | (G << 8) | (B << 16) | (A << 24))

	void GetRGBA(std::uint8_t& r, std::uint8_t& g, std::uint8_t& b, std::uint8_t& a) const noexcept
	{
		r = static_cast<std::uint8_t>(m_Color & 0xFFu);
		g = static_cast<std::uint8_t>((m_Color >> 8) & 0xFFu);
		b = static_cast<std::uint8_t>((m_Color >> 16) & 0xFFu);
		a = static_cast<std::uint8_t>((m_Color >> 24) & 0xFFu);
	}

	void SetRGBA(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a = 255) noexcept
	{
		m_Color = static_cast<std::uint32_t>(r)
			| (static_cast<std::uint32_t>(g) << 8)
			| (static_cast<std::uint32_t>(b) << 16)
			| (static_cast<std::uint32_t>(a) << 24);
	}
};
static_assert(sizeof(CLensFlareGhost) == 0x1C);

class CLensFlareSettings
{
public:
	static constexpr std::size_t kLayerCount = 4;
	static constexpr std::size_t kGhostCount = 8;

	std::uint32_t m_Header0000;                  // 0x0000
	float m_ThresholdMin;                        // 0x0004
	float m_ThresholdMax;                        // 0x0008
	float m_ThresholdCurve;                      // 0x000C
	float m_ExposureMin;                         // 0x0010
	float m_ExposureMax;                         // 0x0014
	float m_BrightnessScale[2];                  // 0x0018
	float m_ChromaShift[2];                      // 0x0020
	float m_FalloffInv;                          // 0x0028
	float m_Param002C;                           // 0x002C
	float m_Desat;                               // 0x0030
	float m_FadeInner;                           // 0x0034
	float m_FadeOuter;                           // 0x0038
	float m_ScaleParams[2];                      // 0x003C
	char m_Pad0044[0x04];                        // 0x0044
	float m_StretchParams[2];                    // 0x0048
	float m_GlobalOpacity;                       // 0x0050
	float m_ExtraStrength;                       // 0x0054
	char m_Pad0058[0x584];                       // 0x0058
	CLensFlareLayer m_Layers[kLayerCount];       // 0x05DC
	float m_GhostFade067C;                       // 0x067C
	float m_GhostScale0680;                      // 0x0680
	CLensFlareGhost m_Ghosts[kGhostCount];       // 0x0684
};
#pragma pack(pop)
static_assert(sizeof(CLensFlareSettings) == 0x764);
static_assert(offsetof(CLensFlareSettings, m_BrightnessScale) == 0x18);
static_assert(offsetof(CLensFlareSettings, m_GlobalOpacity) == 0x50);
static_assert(offsetof(CLensFlareSettings, m_Layers) == 0x5DC);
static_assert(offsetof(CLensFlareSettings, m_GhostFade067C) == 0x67C);
static_assert(offsetof(CLensFlareSettings, m_GhostScale0680) == 0x680);
static_assert(offsetof(CLensFlareSettings, m_Ghosts) == 0x684);
