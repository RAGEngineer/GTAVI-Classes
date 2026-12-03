#pragma once

#include "../rage/vector.hpp"

#include <cstddef>
#include <cstdint>

class CNetworkSpawnConfig
{
public:
	char m_Pad00000[0x27940];               // 0x00000
	char m_SpawnPointMgr[0x0010];           // 0x27940
	char m_AreaExclusionList[0x0008];       // 0x27950
	float m_LevelWaterDepth;                // 0x27958
	float m_GroundToRootOffset;             // 0x2795C
	std::uint8_t m_Flag27960;               // 0x27960
	std::uint8_t m_Pad27961;                // 0x27961
	std::uint8_t m_Flag27962;               // 0x27962
	char m_Pad27963[0x007A5];               // 0x27963
	char m_OcclusionNodeList[0x0018];       // 0x28108
	float m_MinSpawnDistance;               // 0x28120
	float m_MaxSpawnDistance;               // 0x28124
	float m_Tuning28128;                    // 0x28128
	char m_Pad2812C[0x00034];               // 0x2812C
	rage::vector3 m_SpawnOrigin;            // 0x28160
	char m_Pad28170[0x00030];               // 0x28170
	float m_Radius;                         // 0x281A0
	char m_Pad281A4[0x0019C];               // 0x281A4
	char m_SlotConfigs[0x0800];             // 0x28340 (stride 0x20 per slot)
	std::uint32_t m_Field28B40;             // 0x28B40
	char m_Pad28B44[0x036A4];               // 0x28B44
	std::uint32_t m_Field2C1E8;             // 0x2C1E8
	char m_Pad2C1EC[0x0029C];               // 0x2C1EC
	std::uint32_t m_ScriptThreadId;         // 0x2C488
};
static_assert(offsetof(CNetworkSpawnConfig, m_SpawnPointMgr) == 0x27940);
static_assert(offsetof(CNetworkSpawnConfig, m_AreaExclusionList) == 0x27950);
static_assert(offsetof(CNetworkSpawnConfig, m_LevelWaterDepth) == 0x27958);
static_assert(offsetof(CNetworkSpawnConfig, m_GroundToRootOffset) == 0x2795C);
static_assert(offsetof(CNetworkSpawnConfig, m_Flag27960) == 0x27960);
static_assert(offsetof(CNetworkSpawnConfig, m_Flag27962) == 0x27962);
static_assert(offsetof(CNetworkSpawnConfig, m_OcclusionNodeList) == 0x28108);
static_assert(offsetof(CNetworkSpawnConfig, m_MinSpawnDistance) == 0x28120);
static_assert(offsetof(CNetworkSpawnConfig, m_MaxSpawnDistance) == 0x28124);
static_assert(offsetof(CNetworkSpawnConfig, m_Tuning28128) == 0x28128);
static_assert(offsetof(CNetworkSpawnConfig, m_SpawnOrigin) == 0x28160);
static_assert(offsetof(CNetworkSpawnConfig, m_Radius) == 0x281A0);
static_assert(offsetof(CNetworkSpawnConfig, m_SlotConfigs) == 0x28340);
static_assert(offsetof(CNetworkSpawnConfig, m_Field28B40) == 0x28B40);
static_assert(offsetof(CNetworkSpawnConfig, m_Field2C1E8) == 0x2C1E8);
static_assert(offsetof(CNetworkSpawnConfig, m_ScriptThreadId) == 0x2C488);

class CNetworkSpawnConfigHolder
{
public:
	static constexpr std::uintptr_t kHolderPtrRva = 0x0AAE3818u;

	CNetworkSpawnConfig* m_Config;          // 0x0000
	std::uint64_t m_Pad0008;                // 0x0008
	std::uint32_t m_RingCapacity;           // 0x0010
	std::uint32_t m_RingCount;              // 0x0014
	std::uint32_t m_RingHead;               // 0x0018
	std::uint32_t m_Pad001C;                // 0x001C
	void* m_RingEntries;                    // 0x0020 (stride 0x10)
	void* m_PrimaryBuckets;                 // 0x0028
	std::uint32_t m_PrimaryBucketCount;     // 0x0030
	char m_Pad0034[0x000C];                 // 0x0034
	void* m_SecondaryBuckets;               // 0x0040
	std::uint32_t m_SecondaryBucketCount;   // 0x0048
};
static_assert(offsetof(CNetworkSpawnConfigHolder, m_Config) == 0x00);
static_assert(offsetof(CNetworkSpawnConfigHolder, m_RingCapacity) == 0x10);
static_assert(offsetof(CNetworkSpawnConfigHolder, m_RingCount) == 0x14);
static_assert(offsetof(CNetworkSpawnConfigHolder, m_RingHead) == 0x18);
static_assert(offsetof(CNetworkSpawnConfigHolder, m_RingEntries) == 0x20);
static_assert(offsetof(CNetworkSpawnConfigHolder, m_PrimaryBuckets) == 0x28);
static_assert(offsetof(CNetworkSpawnConfigHolder, m_PrimaryBucketCount) == 0x30);
static_assert(offsetof(CNetworkSpawnConfigHolder, m_SecondaryBuckets) == 0x40);
static_assert(offsetof(CNetworkSpawnConfigHolder, m_SecondaryBucketCount) == 0x48);
