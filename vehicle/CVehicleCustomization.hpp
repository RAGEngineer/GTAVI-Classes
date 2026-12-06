#pragma once

#include "../rage/atString.hpp"

#include <cstddef>
#include <cstdint>

namespace rage
{
	enum class eVehicleWheelType : std::int32_t
	{
		VWT_SPORT = 0,
		VWT_MUSCLE = 1,
		VWT_LOWRIDER = 2,
		VWT_SUV = 3,
		VWT_OFFROAD = 4,
		VWT_TUNER = 5,
		VWT_BIKE = 6,
		VWT_HIEND = 7,
		VWT_BENNYS_ORIGINAL = 8
	};

	enum class eVehicleModType : std::int32_t
	{
		VMT_SPOILER = 0,
		VMT_BUMPER_F = 1,
		VMT_BUMPER_R = 2,
		VMT_SKIRT = 3,
		VMT_EXHAUST = 4,
		VMT_CHASSIS = 5,
		VMT_GRILL = 6,
		VMT_BONNET = 7,
		VMT_WING_L = 8,
		VMT_WING_R = 9,
		VMT_ROOF = 10,
		VMT_ENGINE = 11,
		VMT_BRAKES = 12,
		VMT_GEARBOX = 13,
		VMT_HORN = 14,
		VMT_SUSPENSION = 15,
		VMT_ARMOUR = 16,
		VMT_NITROUS = 23,
		VMT_TURBO = 24,
		VMT_SUBWOOFER = 25,
		VMT_TYRE_SMOKE = 26,
		VMT_HYDRAULICS = 27,
		VMT_XENON_LIGHTS = 28,
		VMT_WHEELS = 30,
		VMT_WHEELS_REAR_OR_HYDRAULICS = 31
	};

	enum class eVehiclePlateType : std::int32_t
	{
		VPT_FRONT_AND_BACK_PLATES = 0,
		VPT_FRONT_PLATES = 1,
		VPT_BACK_PLATES = 2,
		VPT_NONE = 3
	};

	enum class eVehicleNeonLight : std::int32_t
	{
		NEON_L = 0,
		NEON_R = 1,
		NEON_F = 2,
		NEON_B = 3
	};

	enum class eVehicleWindowIndex : std::int32_t
	{
		WINDOW_LF = 0,
		WINDOW_RF = 1,
		WINDOW_LR = 2,
		WINDOW_RR = 3,
		WINDOW_LM = 4,
		WINDOW_RM = 5,
		WINDSCREEN_F = 6,
		WINDSCREEN_R = 7
	};

	enum class eVehicleDoorIndex : std::int32_t
	{
		VEH_DOOR_DSIDE_F = 0,
		VEH_DOOR_PSIDE_F = 1,
		VEH_DOOR_DSIDE_R = 2,
		VEH_DOOR_PSIDE_R = 3,
		VEH_BONNET = 4,
		VEH_BOOT = 5
	};
}

struct CVehicleModLink
{
	std::uint32_t m_Pad0000;           // 0x0000
	std::uint32_t m_ModelNameHash;     // 0x0004 (atHashString)
	std::uint64_t m_Field0008;         // 0x0008
	std::uint64_t m_Field0010;         // 0x0010
	std::uint32_t m_Bone;              // 0x0018
	bool m_TurnOffExtra;               // 0x001C
	std::uint8_t m_Pad001D[3];         // 0x001D
};
static_assert(sizeof(CVehicleModLink) == 0x20);
static_assert(offsetof(CVehicleModLink, m_ModelNameHash) == 0x04);
static_assert(offsetof(CVehicleModLink, m_Bone) == 0x18);
static_assert(offsetof(CVehicleModLink, m_TurnOffExtra) == 0x1C);

struct CVehicleModStat
{
	std::uint32_t m_Identifier;        // 0x0000 (atHashString)
	std::uint32_t m_Type;              // 0x0004
	std::uint32_t m_Modifier;          // 0x0008
	float m_AudioApply;                // 0x000C
	std::uint8_t m_Weight;             // 0x0010
	std::uint8_t m_Pad0011[3];         // 0x0011
};
static_assert(sizeof(CVehicleModStat) == 0x14);
static_assert(offsetof(CVehicleModStat, m_Type) == 0x04);
static_assert(offsetof(CVehicleModStat, m_Modifier) == 0x08);
static_assert(offsetof(CVehicleModStat, m_Weight) == 0x10);

struct CVehicleModVisible
{
	std::uint32_t m_Pad0000;                 // 0x0000
	std::uint32_t m_ModelNameHash;           // 0x0004 (atHashString)
	std::uint64_t m_Field0008;               // 0x0008
	std::uint64_t m_Field0010;               // 0x0010
	const char* m_ModShopLabel;              // 0x0018
	rage::atArray<std::uint32_t> m_LinkedModels; // 0x0020
	std::uint8_t m_Field0030[0x10];          // 0x0030
	rage::eVehicleModType m_Type;            // 0x0040
	std::uint32_t m_Bone;                    // 0x0044
	std::uint64_t m_CollisionBone;           // 0x0048
	rage::atArray<std::uint32_t> m_TurnOffBones; // 0x0050
	std::uint32_t m_CameraPos;               // 0x0060
	float m_AudioApply;                      // 0x0064
	std::uint8_t m_Weight;                   // 0x0068
	bool m_TurnOffExtra;                     // 0x0069
	bool m_DisableBonnetCamera;              // 0x006A
	bool m_AllowBonnetSlide;                 // 0x006B
	std::uint8_t m_Pad006C[4];               // 0x006C
};
static_assert(sizeof(CVehicleModVisible) == 0x70);
static_assert(offsetof(CVehicleModVisible, m_ModelNameHash) == 0x04);
static_assert(offsetof(CVehicleModVisible, m_ModShopLabel) == 0x18);
static_assert(offsetof(CVehicleModVisible, m_LinkedModels) == 0x20);
static_assert(offsetof(CVehicleModVisible, m_Type) == 0x40);
static_assert(offsetof(CVehicleModVisible, m_TurnOffBones) == 0x50);
static_assert(offsetof(CVehicleModVisible, m_AudioApply) == 0x64);
static_assert(offsetof(CVehicleModVisible, m_Weight) == 0x68);

struct CVehicleKit__sSlotNameOverride
{
	std::uint64_t m_Slot;              // 0x0000
	const char* m_Name;                // 0x0008
};
static_assert(sizeof(CVehicleKit__sSlotNameOverride) == 0x10);

struct CVehicleKit
{
	std::uint64_t m_KitName;                              // 0x0000
	std::uint64_t m_KitType;                              // 0x0008
	rage::atArray<CVehicleModVisible> m_VisibleMods;      // 0x0010
	rage::atArray<CVehicleModLink> m_LinkMods;            // 0x0020
	rage::atArray<CVehicleModStat> m_StatMods;            // 0x0030
	rage::atArray<CVehicleKit__sSlotNameOverride> m_SlotNames; // 0x0040
	rage::atArray<std::uint64_t> m_LiveryNames;           // 0x0050
};
static_assert(sizeof(CVehicleKit) == 0x60);
static_assert(offsetof(CVehicleKit, m_VisibleMods) == 0x10);
static_assert(offsetof(CVehicleKit, m_LinkMods) == 0x20);
static_assert(offsetof(CVehicleKit, m_StatMods) == 0x30);
static_assert(offsetof(CVehicleKit, m_SlotNames) == 0x40);
static_assert(offsetof(CVehicleKit, m_LiveryNames) == 0x50);

struct CVehicleModelColor
{
	std::uint32_t m_Color;             // 0x0000 (RGBA/BGRA Color32)
	std::int32_t m_MetallicID;         // 0x0004
	std::uint32_t m_AudioColorHash;    // 0x0008
	std::uint32_t m_AudioPrefixHash;   // 0x000C
	const char* m_ColorName;           // 0x0010
};
static_assert(sizeof(CVehicleModelColor) == 0x18);
static_assert(offsetof(CVehicleModelColor, m_Color) == 0x00);
static_assert(offsetof(CVehicleModelColor, m_MetallicID) == 0x04);
static_assert(offsetof(CVehicleModelColor, m_ColorName) == 0x10);

struct CVehicleMetallicSetting
{
	float m_SpecInt;                   // 0x0000
	float m_SpecFalloff;               // 0x0004
	float m_SpecFresnel;               // 0x0008
};
static_assert(sizeof(CVehicleMetallicSetting) == 0x0C);

struct CVehicleWindowColor
{
	std::uint32_t m_Color;             // 0x0000
	std::uint32_t m_NameHash;          // 0x0004
};
static_assert(sizeof(CVehicleWindowColor) == 0x08);

struct CVehicleWheel
{
	std::uint64_t m_WheelName;         // 0x0000
	std::uint64_t m_WheelVariation;    // 0x0008
	const char* m_ModShopLabel;        // 0x0010
	float m_RimRadius;                 // 0x0018
	bool m_Rear;                       // 0x001C
	std::uint8_t m_Pad001D[3];         // 0x001D
};
static_assert(sizeof(CVehicleWheel) == 0x20);
static_assert(offsetof(CVehicleWheel, m_ModShopLabel) == 0x10);
static_assert(offsetof(CVehicleWheel, m_RimRadius) == 0x18);
static_assert(offsetof(CVehicleWheel, m_Rear) == 0x1C);

struct CVehicleModelInfoVarGlobal
{
	static constexpr std::size_t kWheelCategoryCount = 9;

	std::uint8_t m_Pad0000[8];                                        // 0x0000
	rage::atArray<CVehicleModelColor> m_Colors;                       // 0x0008
	rage::atArray<CVehicleMetallicSetting> m_MetallicSettings;        // 0x0018
	rage::atArray<CVehicleWindowColor> m_WindowColors;                // 0x0028
	std::uint8_t m_Sirens[0x10];                                      // 0x0038
	rage::atArray<CVehicleKit> m_Kits;                                // 0x0048
	rage::atArray<CVehicleWheel> m_Wheels[kWheelCategoryCount];       // 0x0058 (0x90 bytes)
};
static_assert(sizeof(CVehicleModelInfoVarGlobal) == 0xE8);
static_assert(offsetof(CVehicleModelInfoVarGlobal, m_Colors) == 0x08);
static_assert(offsetof(CVehicleModelInfoVarGlobal, m_MetallicSettings) == 0x18);
static_assert(offsetof(CVehicleModelInfoVarGlobal, m_WindowColors) == 0x28);
static_assert(offsetof(CVehicleModelInfoVarGlobal, m_Kits) == 0x48);
static_assert(offsetof(CVehicleModelInfoVarGlobal, m_Wheels) == 0x58);

template <typename HashT, typename ObjT = void>
struct CVehicleCatalogNode
{
	char m_Pad0000[0x10];              // 0x0000
	ObjT* m_Object;                    // 0x0010
	std::uint8_t m_Pad0018;            // 0x0018
	std::uint8_t m_Loaded;             // 0x0019 (1 = valid/loaded)
	std::uint8_t m_Pad001A[6];         // 0x001A
	HashT m_Hash;                      // 0x0020 (uint32 hash or uint64 model key)
};
static_assert(offsetof(CVehicleCatalogNode<std::uint32_t>, m_Object) == 0x10);
static_assert(offsetof(CVehicleCatalogNode<std::uint32_t>, m_Loaded) == 0x19);
static_assert(offsetof(CVehicleCatalogNode<std::uint32_t>, m_Hash) == 0x20);

struct CVehicleRuntimeCatalog
{
	char m_Pad0000[0x14];              // 0x0000
	std::uint32_t m_Count;             // 0x0014
	const std::uint32_t* m_RelOffsets; // 0x0018 (relative to *g_VarCatalogBase)
	std::uint8_t m_SortFlag20;         // 0x0020
	std::uint8_t m_SortFlag21;         // 0x0021

	template <typename HashT, typename ObjT = void>
	const CVehicleCatalogNode<HashT, ObjT>* GetNodeAt(std::uint32_t index, std::uintptr_t catalogBase) const noexcept
	{
		if (index >= m_Count || !m_RelOffsets)
			return nullptr;
		const std::uint32_t rel = m_RelOffsets[index];
		if (rel == 0 || catalogBase == 0)
			return nullptr;
		return reinterpret_cast<const CVehicleCatalogNode<HashT, ObjT>*>(catalogBase + static_cast<std::uintptr_t>(rel));
	}

	template <typename HashT, typename ObjT = void>
	const CVehicleCatalogNode<HashT, ObjT>* FindNode(HashT key, std::uintptr_t catalogBase) const noexcept
	{
		if (key == 0 || m_Count == 0 || !m_RelOffsets || catalogBase == 0)
			return nullptr;

		if (m_SortFlag20 == 1 && m_SortFlag21 != 1)
		{
			std::int32_t lo = 0;
			std::int32_t hi = static_cast<std::int32_t>(m_Count) - 1;
			while (lo <= hi)
			{
				const std::int32_t mid = static_cast<std::int32_t>(static_cast<std::uint32_t>(lo + hi) >> 1);
				const auto* node = GetNodeAt<HashT, ObjT>(static_cast<std::uint32_t>(mid), catalogBase);
				if (!node)
					return nullptr;
				if (node->m_Hash == key)
					return (node->m_Loaded == 1) ? node : nullptr;
				if (node->m_Hash < key)
					lo = mid + 1;
				else
					hi = mid - 1;
			}
			return nullptr;
		}

		for (std::uint32_t i = 0; i < m_Count; ++i)
		{
			const auto* node = GetNodeAt<HashT, ObjT>(i, catalogBase);
			if (node && node->m_Hash == key)
				return (node->m_Loaded == 1) ? node : nullptr;
		}
		return nullptr;
	}
};
static_assert(offsetof(CVehicleRuntimeCatalog, m_Count) == 0x14);
static_assert(offsetof(CVehicleRuntimeCatalog, m_RelOffsets) == 0x18);
static_assert(offsetof(CVehicleRuntimeCatalog, m_SortFlag20) == 0x20);
static_assert(offsetof(CVehicleRuntimeCatalog, m_SortFlag21) == 0x21);

struct CVehicleRuntimeKitObject
{
	char m_Pad0000[0x0C];              // 0x0000
	std::uint32_t m_PlateOverrideHash; // 0x000C
	char m_Pad0010[0x48];              // 0x0010
	char m_ModEntriesArray[0x10];      // 0x0058 (+0x04 count, +0x08 data)
	char m_PaletteData[0x10];          // 0x0068 (passed to Slot 0x26 index 2)
};
static_assert(offsetof(CVehicleRuntimeKitObject, m_PlateOverrideHash) == 0x0C);
static_assert(offsetof(CVehicleRuntimeKitObject, m_ModEntriesArray) == 0x58);
static_assert(offsetof(CVehicleRuntimeKitObject, m_PaletteData) == 0x68);

struct CVehicleRuntimeColorObject
{
	char m_Pad0000[0x40];              // 0x0000
	char m_PaletteData[0x10];          // 0x0040 (passed to Slot 0x26 index 3)
};
static_assert(offsetof(CVehicleRuntimeColorObject, m_PaletteData) == 0x40);

struct CVehicleRuntimeVariationObject
{
	char m_Pad0000[0x50];              // 0x0000
	char m_DefaultModsPalette[0x10];   // 0x0050
	char m_Pad0060[0x50];              // 0x0060
	std::uint32_t m_DefaultPlateHash;  // 0x00B0
};
static_assert(offsetof(CVehicleRuntimeVariationObject, m_DefaultModsPalette) == 0x50);
static_assert(offsetof(CVehicleRuntimeVariationObject, m_DefaultPlateHash) == 0xB0);

struct CVehicleCustomizationModGroup
{
	void* m_OwnerEntity;               // 0x0000
	std::uint32_t m_Capacity;          // 0x0008
	std::uint32_t m_Count;             // 0x000C
	void* m_Entries[1];                // 0x0010
};
static_assert(offsetof(CVehicleCustomizationModGroup, m_Capacity) == 0x08);
static_assert(offsetof(CVehicleCustomizationModGroup, m_Count) == 0x0C);
static_assert(offsetof(CVehicleCustomizationModGroup, m_Entries) == 0x10);

struct CVehicleModSlotEntry
{
	char m_Pad0000[0x20];              // 0x0000
	std::uint32_t m_SlotHash;          // 0x0020
	char m_Pad0024[0x08];              // 0x0024
	std::uint32_t m_ModCount;          // 0x002C
	void** m_Mods;                     // 0x0030
	char m_Pad0038[0x18];              // 0x0038
	std::uint32_t* m_ModHashes;        // 0x0050
	char m_SlotFilterBitset[0x18];     // 0x0058
	std::uint8_t m_StartModIndex;      // 0x0070
	std::uint8_t m_HashIndexOffset;    // 0x0071
};
static_assert(offsetof(CVehicleModSlotEntry, m_SlotHash) == 0x20);
static_assert(offsetof(CVehicleModSlotEntry, m_ModCount) == 0x2C);
static_assert(offsetof(CVehicleModSlotEntry, m_Mods) == 0x30);
static_assert(offsetof(CVehicleModSlotEntry, m_ModHashes) == 0x50);
static_assert(offsetof(CVehicleModSlotEntry, m_SlotFilterBitset) == 0x58);
static_assert(offsetof(CVehicleModSlotEntry, m_StartModIndex) == 0x70);
static_assert(offsetof(CVehicleModSlotEntry, m_HashIndexOffset) == 0x71);

struct CVehiclePendingModEntry
{
	void* m_Ptr;                       // 0x0000
	std::uint32_t m_SlotHash;          // 0x0008
	std::uint32_t m_Pad000C;           // 0x000C
	std::uint32_t m_ModHash;           // 0x0010
	std::uint32_t m_Flags;             // 0x0014
};
static_assert(sizeof(CVehiclePendingModEntry) == 0x18);
static_assert(offsetof(CVehiclePendingModEntry, m_SlotHash) == 0x08);
static_assert(offsetof(CVehiclePendingModEntry, m_ModHash) == 0x10);

// ECS Slot 0x1E (CVehicleCustomizationComponent)
class CVehicleCustomizationComponentExt
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x1Eu;
	static constexpr std::uint32_t kMaxAllowedModBits = 0x420u; // 33 * 32

	void* m_VTable;                                   // 0x0000
	void* m_OwnerEntity;                              // 0x0008
	char m_Pad0010[0x7C];                             // 0x0010
	std::uint8_t m_Flags008C;                         // 0x008C
	char m_Pad008D[0x1D3];                            // 0x008D
	std::uint8_t m_AllowedSlotBitset[0x1C];           // 0x0260
	std::uint32_t m_ClearedCount;                     // 0x027C
	std::uint64_t m_Pad0280;                          // 0x0280
	CVehicleCustomizationModGroup* m_RemovedModGroup; // 0x0288
	CVehicleCustomizationModGroup* m_ActiveModGroup;  // 0x0290
	void* m_KitDataPtr;                               // 0x0298
	char m_Pad02A0[0x40];                             // 0x02A0
	std::uint32_t m_KitHash;                          // 0x02E0
	std::uint32_t m_PaintVariationHash;               // 0x02E4
	std::uint32_t m_VariationBitmask[5];              // 0x02E8..0x02FB
	std::uint32_t m_Pad02FC[2];                       // 0x02FC
	std::uint32_t m_SlotCount;                        // 0x0304
	CVehicleModSlotEntry** m_Slots;                   // 0x0308
	char m_Pad0310[0x30];                             // 0x0310
	std::uint32_t m_PendingHashCap;                   // 0x0340
	std::uint32_t m_PendingHashCount;                 // 0x0344
	std::uint32_t* m_PendingHashes;                   // 0x0348
	std::uint32_t m_BaseVariationHash;                // 0x0350
	char m_Pad0354[0x54];                             // 0x0354
	std::uint32_t m_ActiveVariationHash;              // 0x03A8
	char m_Pad03AC[0x08];                             // 0x03AC
	std::uint32_t m_ExtraHashCount;                   // 0x03B4
	std::uint32_t* m_ExtraHashes;                     // 0x03B8
	std::uint32_t m_Pad03C0;                          // 0x03C0
	std::uint32_t m_PendingNodeCount;                 // 0x03C4
	void** m_PendingNodes;                            // 0x03C8
	std::uint32_t m_AllowedModsBitset[33];            // 0x03D0..0x0453 (0x84 bytes)
	char m_Pad0454[0x14];                             // 0x0454
	std::uint32_t m_ModHashCapacity;                  // 0x0468
	std::uint32_t m_ModHashCount;                     // 0x046C
	std::uint32_t* m_ModHashes;                       // 0x0470
	std::uint32_t m_PendingEntryCapacity;             // 0x0478
	std::uint32_t m_PendingEntryCount;                // 0x047C
	CVehiclePendingModEntry* m_PendingEntries;        // 0x0480
	char m_Pad0488[0x20];                             // 0x0488
	std::int32_t m_OverrideKitIndex;                  // 0x04A8
	char m_Pad04AC[0x14];                             // 0x04AC
	float m_CustomizationFloat4C0;                    // 0x04C0
	char m_Pad04C4[0x24];                             // 0x04C4
	std::uint8_t m_Flags4E8;                          // 0x04E8
	std::uint8_t m_DirtyFlags4E9;                     // 0x04E9 (bit 1 = dirty mods)
	std::uint8_t m_Flags4EA;                          // 0x04EA
	std::uint8_t m_Pad04EB[3];                        // 0x04EB
	std::uint8_t m_HasPendingEntries4EE;              // 0x04EE
	std::uint8_t m_HasVariation4EF;                   // 0x04EF
	char m_Pad04F0[0x18];                             // 0x04F0
	void* m_ShaderVarTarget;                          // 0x0508
	std::uint8_t m_Flags510;                          // 0x0510
	char m_Pad0511[7];                                // 0x0511
	std::int8_t m_ModKitIndex;                        // 0x0518
	char m_Pad0519[3];                                // 0x0519
	float m_KitRating;                                // 0x051C

	bool IsModAllowedBitSet(std::uint32_t catalogIndex) const noexcept
	{
		if (catalogIndex >= kMaxAllowedModBits)
			return false;
		return (m_AllowedModsBitset[catalogIndex >> 5] & (1u << (catalogIndex & 31u))) != 0u;
	}
};
static_assert(offsetof(CVehicleCustomizationComponentExt, m_OwnerEntity) == 0x08);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_RemovedModGroup) == 0x288);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_ActiveModGroup) == 0x290);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_KitDataPtr) == 0x298);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_KitHash) == 0x2E0);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_PaintVariationHash) == 0x2E4);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_VariationBitmask) == 0x2E8);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_SlotCount) == 0x304);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_Slots) == 0x308);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_AllowedModsBitset) == 0x3D0);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_ModHashCount) == 0x46C);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_ModHashes) == 0x470);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_PendingEntryCount) == 0x47C);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_PendingEntries) == 0x480);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_OverrideKitIndex) == 0x4A8);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_DirtyFlags4E9) == 0x4E9);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_ModKitIndex) == 0x518);
static_assert(offsetof(CVehicleCustomizationComponentExt, m_KitRating) == 0x51C);

// ECS Slot 0x0D (Variation / Paint / Kit runtime state)
class CVehicleRenderStateSlot0D
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x0Du;

	char m_Pad0000[0x140];             // 0x0000
	std::uint32_t m_VariationHash;     // 0x0140
	char m_Pad0144[0x53C];             // 0x0144
	std::uint32_t m_VariationBitmask[5]; // 0x0680 (synced from Slot 0x1E +0x2E8)
	char m_Pad0694[0x1E];              // 0x0694
	std::uint8_t m_Flags6B2;           // 0x06B2
	char m_Pad06B3[0x21];              // 0x06B3
	std::uint8_t m_Flag6D4;            // 0x06D4
};
static_assert(offsetof(CVehicleRenderStateSlot0D, m_VariationHash) == 0x140);
static_assert(offsetof(CVehicleRenderStateSlot0D, m_VariationBitmask) == 0x680);
static_assert(offsetof(CVehicleRenderStateSlot0D, m_Flags6B2) == 0x6B2);
static_assert(offsetof(CVehicleRenderStateSlot0D, m_Flag6D4) == 0x6D4);

// ECS Slot 0x26 (Shader palette / variation shader binding component)
struct CVehicleShaderPaletteSlotEntry
{
	std::uint8_t m_Flags;              // 0x0000
	std::uint8_t m_Pad0001[7];         // 0x0001
	std::uint32_t m_Cap1;              // 0x0008
	std::uint32_t m_Count1;            // 0x000C
	std::uint32_t* m_Data1;            // 0x0010
	std::uint32_t m_Cap2;              // 0x0018
	std::uint32_t m_Count2;            // 0x001C
	std::uint32_t* m_Data2;            // 0x0020
};
static_assert(sizeof(CVehicleShaderPaletteSlotEntry) == 0x28);

class CVehicleShaderPaletteSlot26
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x26u;

	char m_Pad0000[0x54];                         // 0x0000
	std::uint32_t m_SlotCount;                    // 0x0054
	CVehicleShaderPaletteSlotEntry* m_Slots;      // 0x0058
	char m_Pad0060[0xE8];                         // 0x0060
	std::uint8_t m_UseDirectShaderList;           // 0x0148
	char m_Pad0149[7];                            // 0x0149
	std::uint32_t m_SourceShaderCap;              // 0x0150
	std::uint32_t m_SourceShaderCount;            // 0x0154
	std::uint32_t* m_SourceShaderHashes;          // 0x0158
	rage::atArray<std::uint32_t> m_ShaderKeys;    // 0x0160
	std::uint32_t m_ResolvedVarCap;               // 0x0170
	std::uint32_t m_ResolvedVarCount;             // 0x0174
	std::uint32_t* m_ResolvedVarHashes;           // 0x0178
};
static_assert(offsetof(CVehicleShaderPaletteSlot26, m_SlotCount) == 0x54);
static_assert(offsetof(CVehicleShaderPaletteSlot26, m_Slots) == 0x58);
static_assert(offsetof(CVehicleShaderPaletteSlot26, m_UseDirectShaderList) == 0x148);
static_assert(offsetof(CVehicleShaderPaletteSlot26, m_ResolvedVarHashes) == 0x178);

// ECS Slot 0x31 (Drawable / attached mod objects)
class CVehicleDrawableAttachSlot31
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x31u;

	char m_Pad0000[0x24];              // 0x0000
	std::uint32_t m_AttachCount;       // 0x0024
	void** m_Attachments;              // 0x0028
};
static_assert(offsetof(CVehicleDrawableAttachSlot31, m_AttachCount) == 0x24);
static_assert(offsetof(CVehicleDrawableAttachSlot31, m_Attachments) == 0x28);

class CCustomShaderEffectVehicle
{
public:
	void* m_VTable;                    // 0x0000
	void* m_ShaderEffectType;          // 0x0008
	char m_Pad0010[0x100];             // 0x0010
	std::uint32_t m_OwnerHandle;       // 0x0110 (ECS / fwEntity handle)
	std::uint32_t m_Pad0114;           // 0x0114
	void* m_MaterialOrColorVar;        // 0x0118
	char m_Pad0120[0x55];              // 0x0120
	std::uint8_t m_RenderStateFlags;   // 0x0175
	char m_Pad0176[0x0A];              // 0x0176
	void* m_CachedGfxResource;         // 0x0180
	std::uint8_t m_CachedGfxActive;    // 0x0188
	char m_Pad0189[0x187];             // 0x0189
	std::uint8_t m_Flag0310;           // 0x0310
	char m_Pad0311[0xA3];              // 0x0311
	std::uint32_t m_ActiveModHash3B4;  // 0x03B4
	std::uint32_t m_SecondaryHash3B8;  // 0x03B8
	std::uint32_t m_Pad03BC;           // 0x03BC
	std::int32_t m_ShaderVarRefCount;  // 0x03C0
	char m_Pad03C4[0x4C];              // 0x03C4
	std::uint32_t m_ShaderVarCap;      // 0x0410
	std::uint32_t m_ShaderVarCount;    // 0x0414
	void** m_ShaderVars;               // 0x0418
	void* m_InlineShaderVars[2];       // 0x0420
	std::uint32_t m_CustomFlags430;    // 0x0430 (bit 3 = mod override, bit 5 = siren/emergency)
	std::uint32_t m_ColorSourceType;   // 0x0434 (1 = Colors, 2 = WindowColors)
	void* m_ExtraData438;              // 0x0438
	char m_Pad0440[0x14];              // 0x0440
	std::uint32_t m_SirenHashCount;    // 0x0454
	std::uint32_t* m_SirenHashes;      // 0x0458
};
static_assert(offsetof(CCustomShaderEffectVehicle, m_OwnerHandle) == 0x110);
static_assert(offsetof(CCustomShaderEffectVehicle, m_MaterialOrColorVar) == 0x118);
static_assert(offsetof(CCustomShaderEffectVehicle, m_ActiveModHash3B4) == 0x3B4);
static_assert(offsetof(CCustomShaderEffectVehicle, m_ShaderVars) == 0x418);
static_assert(offsetof(CCustomShaderEffectVehicle, m_CustomFlags430) == 0x430);
static_assert(offsetof(CCustomShaderEffectVehicle, m_ColorSourceType) == 0x434);
static_assert(offsetof(CCustomShaderEffectVehicle, m_SirenHashCount) == 0x454);
