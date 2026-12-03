#pragma once

#include <cstddef>
#include <cstdint>

struct CVehicleSpawnArchetype
{
	char m_Pad0000[0x99];              // 0x0000
	std::uint8_t m_ModelKindBits;      // 0x0099 ((val & 7) == 5 for Vehicle)
	char m_Pad009A[0x696];             // 0x009A
	std::uint16_t m_VehicleStreamId;   // 0x0730
};
static_assert(offsetof(CVehicleSpawnArchetype, m_ModelKindBits) == 0x99);
static_assert(offsetof(CVehicleSpawnArchetype, m_VehicleStreamId) == 0x730);

struct CVehicleAsyncSpawnRequest
{
	char m_Pad0000[0x158];             // 0x0000
	void* m_CompletionCtx0;            // 0x0158
	void* m_CompletionCtx1;            // 0x0160
	void* m_CompletionCleanupFn;       // 0x0168
	char m_Pad0170[0x2C0];             // 0x0170
	char m_PlacementData[0x630];       // 0x0430
	std::uint32_t m_PlacementHandle;   // 0x0A60
	char m_Pad0A64[0xFC];              // 0x0A64
	std::uint16_t m_SubFlags;          // 0x0B60
	char m_Pad0B62[0x0E];              // 0x0B62
	std::uint16_t m_RequestFlags;      // 0x0B70
	std::uint8_t m_StateFlagsB72;      // 0x0B72 (bit 0 = ready/active)
	char m_Pad0B73[0x05];              // 0x0B73
	std::uint8_t m_RequestState;       // 0x0B78
	char m_Pad0B79[0x0F];              // 0x0B79
	float m_Position[4];               // 0x0B88
	std::uint64_t m_ExtraParam;        // 0x0B98
	char m_Pad0BA0[0x10];              // 0x0BA0
};
static_assert(sizeof(CVehicleAsyncSpawnRequest) == 0xBB0);
static_assert(offsetof(CVehicleAsyncSpawnRequest, m_CompletionCleanupFn) == 0x168);
static_assert(offsetof(CVehicleAsyncSpawnRequest, m_PlacementData) == 0x430);
static_assert(offsetof(CVehicleAsyncSpawnRequest, m_PlacementHandle) == 0xA60);
static_assert(offsetof(CVehicleAsyncSpawnRequest, m_RequestFlags) == 0xB70);
static_assert(offsetof(CVehicleAsyncSpawnRequest, m_StateFlagsB72) == 0xB72);
static_assert(offsetof(CVehicleAsyncSpawnRequest, m_RequestState) == 0xB78);
static_assert(offsetof(CVehicleAsyncSpawnRequest, m_Position) == 0xB88);

class CVehicleCreateRequest
{
public:
	void* m_VTable;                    // 0x0000 (0x1461BED90, 45 slots)
	void* m_SecondaryVTable08;         // 0x0008 (0x1461BEE70, 17 slots)
	void* m_SecondaryVTable10;         // 0x0010 (0x1461BEE80, 15 slots)
	void* m_SecondaryVTable18;         // 0x0018 (0x1461BEE90, 13 slots)
	char m_Pad0020[0x38];              // 0x0020
	std::uint8_t m_RequestKind58;      // 0x0058
	char m_Pad0059[0x07];              // 0x0059
	float m_Vec0060[4];                // 0x0060
	void* m_Ptr0070;                   // 0x0070
	void* m_SubObject78;               // 0x0078
	void* m_Ptr0080;                   // 0x0080
	std::uint32_t m_State88;           // 0x0088
	std::uint16_t m_Flag8C;            // 0x008C
	std::uint16_t m_Pad008E;           // 0x008E
	std::int32_t m_Handle90;           // 0x0090 (-1 sentinel)
	std::uint8_t m_Flag94;             // 0x0094
	char m_Pad0095[0x03];              // 0x0095
	std::uint32_t m_Field98;           // 0x0098
	std::uint32_t m_Pad009C;           // 0x009C
	std::uint32_t m_FieldA0;           // 0x00A0
	char m_Pad00A4[0x0C];              // 0x00A4
};
static_assert(sizeof(CVehicleCreateRequest) == 0xB0);
static_assert(offsetof(CVehicleCreateRequest, m_VTable) == 0x00);
static_assert(offsetof(CVehicleCreateRequest, m_SecondaryVTable08) == 0x08);
static_assert(offsetof(CVehicleCreateRequest, m_RequestKind58) == 0x58);
static_assert(offsetof(CVehicleCreateRequest, m_SubObject78) == 0x78);
static_assert(offsetof(CVehicleCreateRequest, m_Flag8C) == 0x8C);
static_assert(offsetof(CVehicleCreateRequest, m_Handle90) == 0x90);
static_assert(offsetof(CVehicleCreateRequest, m_FieldA0) == 0xA0);

class CVehiclePopulation
{
public:
	static constexpr bool kHasVTable = false;

	std::uint32_t m_LockState;         // 0x0000
	std::uint32_t m_Pad0004;           // 0x0004
	std::uint64_t m_WaiterState;       // 0x0008
	std::uint64_t m_SecondaryWaiter;   // 0x0010
	std::uint32_t m_PendingCount;      // 0x0018
	std::uint32_t m_Capacity;          // 0x001C
	std::uint64_t m_Pad0020;           // 0x0020
	std::uint16_t m_StateFlags28;      // 0x0028
	char m_Pad002A[0x16];              // 0x002A
	char m_QueueArray40[0x10];         // 0x0040
	char m_QueueArray50[0x10];         // 0x0050
	std::uint32_t m_MapBucketCount;    // 0x0060
	std::uint32_t m_ActiveSpawnCount;  // 0x0064
	void* m_RequestEntries;            // 0x0068
	char m_QueueArray70[0x10];         // 0x0070
	std::uint32_t m_Field80;           // 0x0080
	std::uint32_t m_Pad0084;           // 0x0084
	std::uint32_t m_ActiveFlag88;      // 0x0088
	std::uint32_t m_Pad008C;           // 0x008C
	std::uint64_t m_PoolThresholds;    // 0x0090
	char m_Pad0098[0x10];              // 0x0098
	std::uint8_t m_FlagA8;             // 0x00A8
	std::uint8_t m_FlagA9;             // 0x00A9
	std::uint8_t m_FlagAA;             // 0x00AA
	char m_Pad00AB[0x05];              // 0x00AB
	std::uint32_t m_FieldB0;           // 0x00B0
	std::uint32_t m_Pad00B4;           // 0x00B4
	std::uint64_t m_StateB8;           // 0x00B8
	std::uint64_t m_StateC0;           // 0x00C0
	char m_TrackingArrayC8[0x10];      // 0x00C8
};
static_assert(sizeof(CVehiclePopulation) == 0xD8);
static_assert(offsetof(CVehiclePopulation, m_LockState) == 0x00);
static_assert(offsetof(CVehiclePopulation, m_PendingCount) == 0x18);
static_assert(offsetof(CVehiclePopulation, m_Capacity) == 0x1C);
static_assert(offsetof(CVehiclePopulation, m_MapBucketCount) == 0x60);
static_assert(offsetof(CVehiclePopulation, m_ActiveSpawnCount) == 0x64);
static_assert(offsetof(CVehiclePopulation, m_RequestEntries) == 0x68);
static_assert(offsetof(CVehiclePopulation, m_ActiveFlag88) == 0x88);
static_assert(offsetof(CVehiclePopulation, m_TrackingArrayC8) == 0xC8);

namespace CVehicleFactoryGlobals
{
	// Singletons & pools
	inline constexpr std::uint32_t kVehiclePopulationRva = 0xA922F10u;       // CVehiclePopulation* (0xD8, non-virtual)
	inline constexpr std::uint32_t kAsyncVehiclePoolRva = 0x926A9A8u;        // fwEntityHandlePool* (cfg 0x23A26452, elem 0xBB0)
	inline constexpr std::uint32_t kAsyncVehiclePoolConfigHash = 0x23A26452u;// fwConfigManager hash
	inline constexpr std::uint32_t kAsyncVehiclePoolElemSize = 0xBB0u;     // element size
	inline constexpr std::uint32_t kAsyncVehicleQueueCapRva = 0xA951D48u;    // uint32_t capacity
	inline constexpr std::uint32_t kAsyncVehicleQueueCountRva = 0xA951D4Cu;  // uint32_t count
	inline constexpr std::uint32_t kAsyncVehicleQueuePtrRva = 0xA951D50u;    // queue array pointer (stride 0x20)
	inline constexpr std::uint32_t kStreamingRegistryRva = 0xA9EC8E0u;       // registry+0x90

	// Functions & native handlers
	inline constexpr std::uint32_t kVehiclePopulationCtorFnRva = 0x5B5CC90u; // CVehiclePopulation::CVehiclePopulation
	inline constexpr std::uint32_t kAsyncVehiclePoolInitFnRva = 0x5B5CD70u;  // allocates g_AsyncVehiclePool (0xBB0 stride)
	inline constexpr std::uint32_t kCreateVehicleAsyncHandlerRva = 0x4A80260u; // VI_CREATE_VEHICLE_ASYNC native handler
	inline constexpr std::uint32_t kCreateVehicleAsyncFnRva = 0x12BA420u;    // allocates from kAsyncVehiclePoolRva
	inline constexpr std::uint32_t kResolveVehSpawnReqFnRva = 0x179D200u;    // resolves streaming resource
	inline constexpr std::uint32_t kAllocVehCreateReqFnRva = 0x179D390u;     // allocates 0xB0-byte CVehicleCreateRequest
	inline constexpr std::uint32_t kVehCreateReqCtorFnRva = 0x179D3C0u;      // CVehicleCreateRequest ctor
	inline constexpr std::uint32_t kDeleteVehicleHandlerRva = 0x4A80530u;    // DELETE_VEHICLE native handler
	inline constexpr std::uint32_t kDeleteVehicleCoreFnRva = 0x1D291E0u;     // vehicle deletion core

	// VTables
	inline constexpr std::uint32_t kVehCreateReqVTableRva = 0x61BED90u;      // 45 slots (primary)
	inline constexpr std::uint32_t kVehCreateReqVTable08Rva = 0x61BEE70u;    // 17 slots (secondary +0x08)
	inline constexpr std::uint32_t kVehCreateReqVTable10Rva = 0x61BEE80u;    // 15 slots (secondary +0x10)
	inline constexpr std::uint32_t kVehCreateReqVTable18Rva = 0x61BEE90u;    // 13 slots (secondary +0x18)
	inline constexpr std::uint32_t kVehReqHelperVTableRva = 0x63CDD30u;      // 23 slots
}
