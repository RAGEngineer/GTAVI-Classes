#pragma once

#include "../rage/atString.hpp"
#include "../rage/vector.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>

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

	inline constexpr int CoronaScreenspaceExpansion = 444; // -> CTimeCycleKeyframe + 0x6F0
	inline constexpr int LensflareVisibility = 445;        // -> CTimeCycleKeyframe + 0x6F4

	inline constexpr int WindSpeedMult = 1105;
	inline constexpr int VfxLightningMult = 1142;
	inline constexpr int NoWeatherFx = 1206;
	inline constexpr int NoGpuFx = 1207;
	inline constexpr int NoRain = 1208;
	inline constexpr int FarClip = 1329;

	[[nodiscard]] constexpr std::uint32_t HashName(const char* name) noexcept
	{
		if (!name)
			return 0u;

		std::uint32_t hash = 0u;
		while (*name)
		{
			char ch = *name++;
			if (ch >= 'A' && ch <= 'Z')
				ch = static_cast<char>(ch + ('a' - 'A'));
			hash += static_cast<std::uint8_t>(ch);
			hash += (hash << 10);
			hash ^= (hash >> 6);
		}
		hash += (hash << 3);
		hash ^= (hash >> 11);
		hash += (hash << 15);
		return hash;
	}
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

struct CTimeCycleModifierVar
{
	std::int32_t m_VarIndex; // 0x0000
	float m_Mod1;            // 0x0004
	float m_Mod2;            // 0x0008
};
static_assert(sizeof(CTimeCycleModifierVar) == 0x0C);

struct CTimeCycleModifierRemap
{
	std::uint32_t m_FromHash; // 0x0000
	std::uint32_t m_ToHash;   // 0x0004
};
static_assert(sizeof(CTimeCycleModifierRemap) == 0x08);
#pragma pack(pop)

struct CTimeCycleSubModifier
{
	std::uint32_t m_ModifierIndex; // 0x0000
	float m_Weight;                // 0x0004
	std::uint64_t m_Pad0008;       // 0x0008
};
static_assert(sizeof(CTimeCycleSubModifier) == 0x10);

class CTimeCycleModifier
{
public:
	static constexpr std::uint32_t kFlagAttenuateInterior = 1u << 2; // 0x04: scales strength by (1.0f - interiorAttenuation)
	static constexpr std::uint32_t kFlagDisabled          = 1u << 6; // 0x40
	static constexpr std::uint32_t kFlagSecondaryPass     = 1u << 7; // 0x80: queued in pass 1 instead of pass 0

	std::uint32_t m_VarCapacity;                             // 0x0000
	std::uint32_t m_VarCount;                                // 0x0004
	CTimeCycleModifierVar* m_Vars;                           // 0x0008 (points to &m_InlineVar when inline)
	CTimeCycleModifierVar m_InlineVar;                       // 0x0010
	std::uint32_t m_Pad001C;                                 // 0x001C
	std::uint32_t m_UserDataFlags;                           // 0x0020
	std::uint32_t m_Pad0024;                                 // 0x0024
	rage::atArray<CTimeCycleSubModifier> m_SubModifiers;     // 0x0028
	std::uint32_t m_Hash;                                    // 0x0038
	std::uint32_t m_Pad003C;                                 // 0x003C
	void* m_UserData;                                        // 0x0040
	std::uint32_t m_Flags;                                   // 0x0048
	std::int32_t m_ExtraDataIndex;                           // 0x004C
	std::int32_t m_DefaultMask;                              // 0x0050
	std::int32_t m_MaskIndex;                                // 0x0054
	float m_MaskScale;                                       // 0x0058
	std::uint32_t m_Pad005C;                                 // 0x005C

	[[nodiscard]] CTimeCycleModifierVar* FindVar(std::int32_t varIndex) noexcept
	{
		if (!m_Vars)
			return nullptr;
		for (std::uint32_t i = 0; i < m_VarCount; ++i)
		{
			if (m_Vars[i].m_VarIndex == varIndex)
				return &m_Vars[i];
		}
		return nullptr;
	}

	[[nodiscard]] const CTimeCycleModifierVar* FindVar(std::int32_t varIndex) const noexcept
	{
		if (!m_Vars)
			return nullptr;
		for (std::uint32_t i = 0; i < m_VarCount; ++i)
		{
			if (m_Vars[i].m_VarIndex == varIndex)
				return &m_Vars[i];
		}
		return nullptr;
	}

	bool SetExistingVar(std::int32_t varIndex, float mod1, float mod2 = 1.0f) noexcept
	{
		if (auto* var = FindVar(varIndex))
		{
			var->m_Mod1 = mod1;
			var->m_Mod2 = mod2;
			return true;
		}
		return false;
	}

	void SetEnabled(bool enabled) noexcept
	{
		if (enabled)
			m_Flags &= ~kFlagDisabled;
		else
			m_Flags |= kFlagDisabled;
	}

	[[nodiscard]] bool IsEnabled() const noexcept
	{
		return (m_Flags & kFlagDisabled) == 0u;
	}
};
static_assert(sizeof(CTimeCycleModifier) == 0x60);
static_assert(offsetof(CTimeCycleModifier, m_Vars) == 0x08);
static_assert(offsetof(CTimeCycleModifier, m_InlineVar) == 0x10);
static_assert(offsetof(CTimeCycleModifier, m_SubModifiers) == 0x28);
static_assert(offsetof(CTimeCycleModifier, m_Hash) == 0x38);
static_assert(offsetof(CTimeCycleModifier, m_Flags) == 0x48);
static_assert(offsetof(CTimeCycleModifier, m_DefaultMask) == 0x50);
static_assert(offsetof(CTimeCycleModifier, m_MaskIndex) == 0x54);
static_assert(offsetof(CTimeCycleModifier, m_MaskScale) == 0x58);

struct CTimeCycleModifierLookupEntry
{
	std::uint32_t m_Hash;          // 0x0000
	std::uint32_t m_Pad0004;       // 0x0004
	CTimeCycleModifier* m_Modifier;// 0x0008
};
static_assert(sizeof(CTimeCycleModifierLookupEntry) == 0x10);

struct CTimeCycleQueuedModifier
{
	CTimeCycleModifier* m_Modifier; // 0x0000
	float m_Strength;               // 0x0008
	std::int32_t m_Mask;            // 0x000C
	std::uint64_t m_UserHandle;     // 0x0010
};
static_assert(sizeof(CTimeCycleQueuedModifier) == 0x18);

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
	static constexpr std::size_t kMaxExtraModifierSlots = 64;
	static constexpr std::size_t kMaxStackEntries       = 32;

	char pad_0000[0x48];                                        // 0x0000
	CTimeCycleModifierRemap m_ModifierRemaps[4];                // 0x0048
	std::int32_t m_ModifierRemapCount;                          // 0x0068
	std::uint32_t pad_006C;                                     // 0x006C
	rage::atArray<CTimeCycleModifier*> m_Modifiers;             // 0x0070
	std::uint8_t m_ModifierLookupSorted;                        // 0x0080
	std::uint8_t pad_0081[7];                                   // 0x0081
	rage::atArray<CTimeCycleModifierLookupEntry> m_ModifierLookup; // 0x0088
	char pad_0098[0x1458];                                      // 0x0098
	void* m_ModifierStack[kMaxStackEntries];                    // 0x14F0
	std::int32_t m_ModifierStackCount;                          // 0x15F0
	char pad_15F4[0xAC];                                        // 0x15F4
	rage::atArray<CTimeCycleQueuedModifier> m_ApplyQueue0;      // 0x16A0
	rage::atArray<CTimeCycleQueuedModifier> m_ApplyQueue1;      // 0x16B0
	char pad_16C0[0x190];                                       // 0x16C0
	std::uint32_t m_NumVarOverrides;                            // 0x1850
	CTimeCycleVarOverride m_VarOverrides[128];                  // 0x1854
	std::uint32_t m_NumCachedOverrides;                         // 0x1E54
	CTimeCycleVarOverride m_CachedOverrides[128];               // 0x1E58
	std::uint32_t pad_2458[4];                                  // 0x2458
	std::uint32_t m_OverrideBucketCount;                        // 0x2468
	std::uint32_t m_OverrideItemCount;                          // 0x246C
	void* m_OverrideBuckets;                                    // 0x2470
	char pad_2478[0x08];                                        // 0x2478
	CTimeCycleKeyframe m_CurrentKeyframe;                       // 0x2480
	char pad_3A7C[0x17C4];                                      // 0x3A7C
	std::uint8_t m_UseModifierOverrides;                        // 0x5240
	std::uint8_t pad_5241[3];                                   // 0x5241
	std::int32_t m_ModifierIndex;                               // 0x5244
	float m_ModifierStrength;                                   // 0x5248
	std::int32_t m_TransitionModifierIndex;                     // 0x524C
	float m_TransitionStrength;                                 // 0x5250
	float m_TransitionSpeed;                                    // 0x5254
	std::uint8_t m_TransitioningOut;                            // 0x5258
	std::uint8_t pad_5259[3];                                   // 0x5259
	char pad_525C[0x3C];                                        // 0x525C
	std::uint64_t m_ExtraModifierSlotMask;                      // 0x5298
	std::int32_t m_ExtraModifierIndices[kMaxExtraModifierSlots];// 0x52A0
	float m_ExtraModifierStrengths[kMaxExtraModifierSlots];     // 0x53A0
	std::uint32_t pad_54A0;                                     // 0x54A0
	std::int32_t m_ExtraModifierIndex;                          // 0x54A4
	float m_ExtraModifierStrength;                              // 0x54A8
	std::uint8_t m_EnableExtraModifier;                         // 0x54AC
	std::uint8_t pad_54AD[3];                                   // 0x54AD
	rage::atArray<std::int32_t> m_ExtraRegionModifierIndices;   // 0x54B0
	CTimeCycleModifier m_CustomModifier;                        // 0x54C0
	char pad_5520[0x2C];                                        // 0x5520
	float m_InteriorModifierAttenuation;                        // 0x554C
	char pad_5550[0x0C];                                        // 0x5550
	std::uint32_t m_CurrentInteriorNameHash;                    // 0x555C
	float m_GlobalModifierStrength;                             // 0x5560
	std::int32_t m_SecondaryModifierIndex;                      // 0x5564
	char pad_5568[0x88];                                        // 0x5568
	std::uint64_t m_ScriptRegionSlotMask;                       // 0x55F0
	std::int32_t m_ScriptRegionIndices[kMaxExtraModifierSlots]; // 0x55F8

	CTimeCycleKeyframe& GetRenderKeyframe0() noexcept
	{
		return *reinterpret_cast<CTimeCycleKeyframe*>(reinterpret_cast<std::uint8_t*>(this) + 0x2A7C);
	}

	CTimeCycleKeyframe& GetRenderKeyframe1() noexcept
	{
		return *reinterpret_cast<CTimeCycleKeyframe*>(reinterpret_cast<std::uint8_t*>(this) + 0x413C);
	}

	std::uint8_t& UseModifierOverrides() noexcept { return m_UseModifierOverrides; }
	std::int32_t& ModifierIndex() noexcept { return m_ModifierIndex; }
	float& ModifierStrength() noexcept { return m_ModifierStrength; }

	[[nodiscard]] std::uint16_t GetModifierCount() const noexcept
	{
		return m_Modifiers.m_Count;
	}

	[[nodiscard]] CTimeCycleModifier* GetModifierByIndex(std::int32_t index) const noexcept
	{
		if (index < 0 || static_cast<std::uint32_t>(index) >= m_Modifiers.m_Count || !m_Modifiers.m_Elements)
			return nullptr;
		return m_Modifiers.m_Elements[index];
	}

	[[nodiscard]] CTimeCycleModifier* FindModifier(std::uint32_t nameHash) const noexcept
	{
		if (nameHash == 0u || !m_ModifierLookup.m_Elements || m_ModifierLookup.m_Count == 0u)
			return nullptr;

		const std::int32_t remapCount = (m_ModifierRemapCount > 4) ? 4 : m_ModifierRemapCount;
		for (std::int32_t i = 0; i < remapCount; ++i)
		{
			if (m_ModifierRemaps[i].m_FromHash == nameHash)
			{
				nameHash = m_ModifierRemaps[i].m_ToHash;
				break;
			}
		}

		const auto* begin = m_ModifierLookup.m_Elements;
		const auto* end = begin + m_ModifierLookup.m_Count;

		if (m_ModifierLookupSorted != 0u)
		{
			const auto* it = std::lower_bound(begin, end, nameHash,
				[](const CTimeCycleModifierLookupEntry& entry, std::uint32_t targetHash) noexcept
				{
					return entry.m_Hash < targetHash;
				});
			if (it != end && it->m_Hash == nameHash)
				return it->m_Modifier;
			return nullptr;
		}

		for (const auto* it = begin; it != end; ++it)
		{
			if (it->m_Hash == nameHash)
				return it->m_Modifier;
		}
		return nullptr;
	}

	[[nodiscard]] CTimeCycleModifier* FindModifier(const char* name) const noexcept
	{
		return FindModifier(TimeCycleVar::HashName(name));
	}

	[[nodiscard]] std::int32_t FindModifierIndex(std::uint32_t nameHash) const noexcept
	{
		const CTimeCycleModifier* target = FindModifier(nameHash);
		if (!target || !m_Modifiers.m_Elements)
			return -1;

		for (std::uint16_t i = 0; i < m_Modifiers.m_Count; ++i)
		{
			if (m_Modifiers.m_Elements[i] == target)
				return static_cast<std::int32_t>(i);
		}
		return -1;
	}

	[[nodiscard]] std::int32_t FindModifierIndex(const char* name) const noexcept
	{
		return FindModifierIndex(TimeCycleVar::HashName(name));
	}

	bool SetModifierByIndex(std::int32_t index) noexcept
	{
		m_ModifierIndex = index;
		m_TransitionModifierIndex = -1;
		m_TransitioningOut = 0;
		return index >= 0;
	}

	bool SetModifier(std::uint32_t nameHash) noexcept
	{
		return SetModifierByIndex(FindModifierIndex(nameHash));
	}

	bool SetModifier(const char* name) noexcept
	{
		return SetModifierByIndex(FindModifierIndex(name));
	}

	bool SetModifier(std::uint32_t nameHash, float strength) noexcept
	{
		m_ModifierStrength = strength;
		return SetModifier(nameHash);
	}

	bool SetModifier(const char* name, float strength) noexcept
	{
		m_ModifierStrength = strength;
		return SetModifier(name);
	}

	void SetModifierStrength(float strength) noexcept
	{
		m_ModifierStrength = strength;
	}

	void ClearModifier() noexcept
	{
		m_ModifierIndex = -1;
		m_ModifierStrength = 1.0f;
		m_TransitionModifierIndex = -1;
		m_TransitionStrength = 0.0f;
		m_TransitionSpeed = 0.0f;
		m_TransitioningOut = 0;
	}

	bool SetTransitionModifierByIndex(std::int32_t index, float durationSec) noexcept
	{
		m_TransitionModifierIndex = index;
		m_TransitionStrength = 0.0f;
		m_TransitionSpeed = (durationSec > 0.0f) ? (m_ModifierStrength / durationSec) : m_ModifierStrength;
		m_TransitioningOut = 0;
		return index >= 0;
	}

	bool SetTransitionModifier(std::uint32_t nameHash, float durationSec) noexcept
	{
		return SetTransitionModifierByIndex(FindModifierIndex(nameHash), durationSec);
	}

	bool SetTransitionModifier(const char* name, float durationSec) noexcept
	{
		return SetTransitionModifierByIndex(FindModifierIndex(name), durationSec);
	}

	void TransitionOutOfModifier(float durationSec) noexcept
	{
		m_TransitioningOut = 1;
		m_TransitionStrength = m_ModifierStrength;
		m_TransitionSpeed = (durationSec > 0.0f) ? (m_ModifierStrength / durationSec) : m_ModifierStrength;
	}

	bool SetExtraModifierByIndex(std::int32_t index, float strength = 1.0f) noexcept
	{
		if (index < 0)
		{
			ClearExtraModifier();
			return false;
		}
		m_ExtraModifierIndex = index;
		m_ExtraModifierStrength = strength;
		m_EnableExtraModifier = 1;
		return true;
	}

	bool SetExtraModifier(std::uint32_t nameHash, float strength = 1.0f) noexcept
	{
		return SetExtraModifierByIndex(FindModifierIndex(nameHash), strength);
	}

	bool SetExtraModifier(const char* name, float strength = 1.0f) noexcept
	{
		return SetExtraModifierByIndex(FindModifierIndex(name), strength);
	}

	void ClearExtraModifier() noexcept
	{
		m_ExtraModifierIndex = -1;
		m_ExtraModifierStrength = 0.0f;
		m_EnableExtraModifier = 0;
	}

	bool SetExtraModifierSlotByIndex(std::int32_t modIndex, float strength = 1.0f, bool updateIfExists = true) noexcept
	{
		if (modIndex < 0)
			return false;

		std::int32_t firstFreeSlot = -1;
		for (std::size_t slot = 0; slot < kMaxExtraModifierSlots; ++slot)
		{
			const std::uint64_t bit = 1ull << slot;
			if ((m_ExtraModifierSlotMask & bit) != 0ull)
			{
				if (m_ExtraModifierIndices[slot] == modIndex)
				{
					if (!updateIfExists)
						return false;
					m_ExtraModifierStrengths[slot] = strength;
					return true;
				}
			}
			else if (firstFreeSlot < 0)
			{
				firstFreeSlot = static_cast<std::int32_t>(slot);
			}
		}

		if (firstFreeSlot < 0)
			return false;

		const auto slot = static_cast<std::size_t>(firstFreeSlot);
		m_ExtraModifierSlotMask |= (1ull << slot);
		m_ExtraModifierIndices[slot] = modIndex;
		m_ExtraModifierStrengths[slot] = strength;
		return true;
	}

	bool SetExtraModifierSlot(std::uint32_t nameHash, float strength = 1.0f, bool updateIfExists = true) noexcept
	{
		return SetExtraModifierSlotByIndex(FindModifierIndex(nameHash), strength, updateIfExists);
	}

	bool SetExtraModifierSlot(const char* name, float strength = 1.0f, bool updateIfExists = true) noexcept
	{
		return SetExtraModifierSlotByIndex(FindModifierIndex(name), strength, updateIfExists);
	}

	bool ClearExtraModifierSlotByIndex(std::int32_t modIndex) noexcept
	{
		if (modIndex < 0)
			return false;

		bool removed = false;
		for (std::size_t slot = 0; slot < kMaxExtraModifierSlots; ++slot)
		{
			const std::uint64_t bit = 1ull << slot;
			if ((m_ExtraModifierSlotMask & bit) != 0ull && m_ExtraModifierIndices[slot] == modIndex)
			{
				m_ExtraModifierSlotMask &= ~bit;
				m_ExtraModifierIndices[slot] = -1;
				m_ExtraModifierStrengths[slot] = 0.0f;
				removed = true;
			}
		}
		return removed;
	}

	bool ClearExtraModifierSlot(std::uint32_t nameHash) noexcept
	{
		return ClearExtraModifierSlotByIndex(FindModifierIndex(nameHash));
	}

	bool ClearExtraModifierSlot(const char* name) noexcept
	{
		return ClearExtraModifierSlotByIndex(FindModifierIndex(name));
	}

	void ClearAllExtraModifierSlots() noexcept
	{
		m_ExtraModifierSlotMask = 0ull;
		for (std::size_t slot = 0; slot < kMaxExtraModifierSlots; ++slot)
		{
			m_ExtraModifierIndices[slot] = -1;
			m_ExtraModifierStrengths[slot] = 0.0f;
		}
	}
};

static_assert(offsetof(CTimeCycle, m_ModifierRemaps) == 0x0048);
static_assert(offsetof(CTimeCycle, m_ModifierRemapCount) == 0x0068);
static_assert(offsetof(CTimeCycle, m_Modifiers) == 0x0070);
static_assert(offsetof(CTimeCycle, m_ModifierLookupSorted) == 0x0080);
static_assert(offsetof(CTimeCycle, m_ModifierLookup) == 0x0088);
static_assert(offsetof(CTimeCycle, m_ModifierStack) == 0x14F0);
static_assert(offsetof(CTimeCycle, m_ModifierStackCount) == 0x15F0);
static_assert(offsetof(CTimeCycle, m_ApplyQueue0) == 0x16A0);
static_assert(offsetof(CTimeCycle, m_ApplyQueue1) == 0x16B0);
static_assert(offsetof(CTimeCycle, m_NumVarOverrides) == 0x1850);
static_assert(offsetof(CTimeCycle, m_VarOverrides) == 0x1854);
static_assert(offsetof(CTimeCycle, m_NumCachedOverrides) == 0x1E54);
static_assert(offsetof(CTimeCycle, m_OverrideBucketCount) == 0x2468);
static_assert(offsetof(CTimeCycle, m_CurrentKeyframe) == 0x2480);
static_assert(offsetof(CTimeCycle, m_UseModifierOverrides) == 0x5240);
static_assert(offsetof(CTimeCycle, m_ModifierIndex) == 0x5244);
static_assert(offsetof(CTimeCycle, m_ModifierStrength) == 0x5248);
static_assert(offsetof(CTimeCycle, m_TransitionModifierIndex) == 0x524C);
static_assert(offsetof(CTimeCycle, m_TransitionStrength) == 0x5250);
static_assert(offsetof(CTimeCycle, m_TransitionSpeed) == 0x5254);
static_assert(offsetof(CTimeCycle, m_TransitioningOut) == 0x5258);
static_assert(offsetof(CTimeCycle, m_ExtraModifierSlotMask) == 0x5298);
static_assert(offsetof(CTimeCycle, m_ExtraModifierIndices) == 0x52A0);
static_assert(offsetof(CTimeCycle, m_ExtraModifierStrengths) == 0x53A0);
static_assert(offsetof(CTimeCycle, m_ExtraModifierIndex) == 0x54A4);
static_assert(offsetof(CTimeCycle, m_ExtraModifierStrength) == 0x54A8);
static_assert(offsetof(CTimeCycle, m_EnableExtraModifier) == 0x54AC);
static_assert(offsetof(CTimeCycle, m_ExtraRegionModifierIndices) == 0x54B0);
static_assert(offsetof(CTimeCycle, m_CustomModifier) == 0x54C0);
static_assert(offsetof(CTimeCycle, m_InteriorModifierAttenuation) == 0x554C);
static_assert(offsetof(CTimeCycle, m_CurrentInteriorNameHash) == 0x555C);
static_assert(offsetof(CTimeCycle, m_GlobalModifierStrength) == 0x5560);
static_assert(offsetof(CTimeCycle, m_SecondaryModifierIndex) == 0x5564);
static_assert(offsetof(CTimeCycle, m_ScriptRegionSlotMask) == 0x55F0);
static_assert(offsetof(CTimeCycle, m_ScriptRegionIndices) == 0x55F8);
