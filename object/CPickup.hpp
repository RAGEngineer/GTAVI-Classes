#pragma once

#include <cstddef>
#include <cstdint>

struct CPickupVTable
{
	void* m_Slots[17]; // [0]=0x3342440, [5]=0x06151A0, [8]=0x333F640, [9]=0x333F660, [10]=0x2513B40, [11]=0x57E7470, [12]=0x333F670, [14]=0x333F770, [16]=0x333F8E0
};
static_assert(sizeof(CPickupVTable) == 17 * sizeof(void*));

struct CPickupProxyVTable
{
	void* m_Slots[41];
};
static_assert(sizeof(CPickupProxyVTable) == 41 * sizeof(void*));

class CPickup
{
public:
	void* m_VTable;                    // 0x0000 (0x1463F89C0, 17 slots)
	std::uint32_t m_PlacementHash;     // 0x0008
	std::uint32_t m_Pad000C;           // 0x000C
	float m_Vec0010[4];                // 0x0010
	std::uint16_t m_Flags0020;         // 0x0020
	char m_Pad0022[0x06];              // 0x0022
	void* m_Ptr0028;                   // 0x0028
	std::uint8_t m_EntityType;         // 0x0030 (0xFF until registered)
	char m_Pad0031[0x0F];              // 0x0031
	void* m_EntityProxyVTable;         // 0x0040 (0x1463F8D30, 41 slots)
	char m_Pad0048[0x08];              // 0x0048
	char m_RegNode0050[0x18];          // 0x0050
	std::uint16_t m_Flags0068;         // 0x0068
	std::uint16_t m_Pad006A;           // 0x006A
	std::uint32_t m_State006C;         // 0x006C
	char m_Pad0070[0x08];              // 0x0070
	void* m_Ptr0078;                   // 0x0078
	std::uint32_t m_Flags0080;         // 0x0080
	char m_Pad0084[0x77];              // 0x0084
	std::uint8_t m_PickupFlagsFB;      // 0x00FB (bitmask 0x50)
	char m_Pad00FC[0x14];              // 0x00FC
	float m_CustomAmountOrScale;       // 0x0110
};
static_assert(offsetof(CPickup, m_PlacementHash) == 0x08);
static_assert(offsetof(CPickup, m_EntityType) == 0x30);
static_assert(offsetof(CPickup, m_EntityProxyVTable) == 0x40);
static_assert(offsetof(CPickup, m_RegNode0050) == 0x50);
static_assert(offsetof(CPickup, m_Flags0068) == 0x68);
static_assert(offsetof(CPickup, m_State006C) == 0x6C);
static_assert(offsetof(CPickup, m_Ptr0078) == 0x78);
static_assert(offsetof(CPickup, m_Flags0080) == 0x80);
static_assert(offsetof(CPickup, m_PickupFlagsFB) == 0xFB);
static_assert(offsetof(CPickup, m_CustomAmountOrScale) == 0x110);

struct CPickupPlacementDataEntry
{
	char m_Pad0000[0x10];              // 0x0000
	const std::uint32_t* m_ModelInfo;  // 0x0010 (+0x10 = model hash)
	std::uint8_t m_Pad0018;            // 0x0018
	std::uint8_t m_HasModelOverride;   // 0x0019
	char m_Pad001A[0x06];              // 0x001A
	std::uint32_t m_PickupHash;        // 0x0020 (JOAAT)
	std::uint32_t m_Pad0024;           // 0x0024
	const void* m_PlacementOverride;   // 0x0028
};
static_assert(offsetof(CPickupPlacementDataEntry, m_ModelInfo) == 0x10);
static_assert(offsetof(CPickupPlacementDataEntry, m_HasModelOverride) == 0x19);
static_assert(offsetof(CPickupPlacementDataEntry, m_PickupHash) == 0x20);
static_assert(offsetof(CPickupPlacementDataEntry, m_PlacementOverride) == 0x28);

class CPickupDataStore
{
public:
	void* m_VTable;                    // 0x0000
	char m_Pad0008[0x0C];              // 0x0008
	std::uint32_t m_Count;             // 0x0014
	const std::uint32_t* m_Offsets;    // 0x0018 (offsets relative to g_ResourceHeapBase 0x14AB83EC0)
	std::uint8_t m_bSorted0;           // 0x0020
	std::uint8_t m_bSorted1;           // 0x0021
};
static_assert(offsetof(CPickupDataStore, m_Count) == 0x14);
static_assert(offsetof(CPickupDataStore, m_Offsets) == 0x18);
static_assert(offsetof(CPickupDataStore, m_bSorted0) == 0x20);

class CPickupManager
{
public:
	static constexpr bool kHasVTable = false;

	char m_Pad0000[0x10];              // 0x0000 (no vtable)
	std::uint32_t m_Flags10;           // 0x0010
	char m_Pad0014[0x03];              // 0x0014
	std::uint8_t m_Flag17;             // 0x0017
	void* m_WorldQuadTree;             // 0x0018
	CPickup* m_RecentPickups[10];      // 0x0020 (max 10)
	std::int32_t m_RecentPickupCount;  // 0x0070
	std::uint32_t m_Pad0074;           // 0x0074
	char m_Pad0078[0x84];              // 0x0078
	float m_ConfigFloatFC[2];          // 0x00FC
	std::uint32_t m_State104Lo;        // 0x0104
	std::uint32_t m_State104Hi;        // 0x0108
	std::uint32_t m_MaxMask10C;        // 0x010C
	std::uint8_t m_Flag110;            // 0x0110
	char m_Pad0111[0x03];              // 0x0111
	std::uint32_t m_Field114;          // 0x0114
	std::uint64_t m_Pad0118;           // 0x0118
};
static_assert(sizeof(CPickupManager) == 0x120);
static_assert(offsetof(CPickupManager, m_WorldQuadTree) == 0x18);
static_assert(offsetof(CPickupManager, m_RecentPickups) == 0x20);
static_assert(offsetof(CPickupManager, m_RecentPickupCount) == 0x70);
static_assert(offsetof(CPickupManager, m_ConfigFloatFC) == 0xFC);
static_assert(offsetof(CPickupManager, m_MaxMask10C) == 0x10C);

namespace CPickupGlobals
{
	inline constexpr std::uint32_t kPickupManagerRva = 0xAAD4508u;       // CPickupManager* (0x120 bytes, non-virtual)
	inline constexpr std::uint32_t kPickupDataStoreRva = 0xAAE38B8u;     // CPickupDataStore*
	inline constexpr std::uint32_t kPickupPoolRva = 0x90964E0u;          // rage::fwEntityHandlePool* (0xFFFFFE sentinel)
	inline constexpr std::uint32_t kResourceHeapBaseRva = 0xAB83EC0u;    // resource heap base
	inline constexpr std::uint32_t kInitPickupMgrFnRva = 0x5BE5D10u;     // initializes CPickupManager singleton
	inline constexpr std::uint32_t kPickupMgrCtorFnRva = 0x5BE5DE0u;     // CPickupManager::CPickupManager
	inline constexpr std::uint32_t kCreatePickupHandlerRva = 0x4C12CA0u; // CREATE_PICKUP native handler
	inline constexpr std::uint32_t kCreatePickupCoreFnRva = 0x3341CA0u;  // CPickupManager::CreatePickup
	inline constexpr std::uint32_t kPickupCtorFnRva = 0x3341F40u;        // CPickup::CPickup

	// VTables
	inline constexpr std::uint32_t kPickupVTableRva = 0x63F89C0u;        // 17 slots
	inline constexpr std::uint32_t kPickupProxyVTableRva = 0x63F8D30u;   // 41 slots (+0x40 embedded proxy)
}
