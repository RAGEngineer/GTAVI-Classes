#pragma once

#include <cstddef>
#include <cstdint>

struct CPedStreamingResourceVTable
{
	void* m_Slots[30]; // slot 29 (+0xE8): bool (*IsValidOrLoaded)(void*)
};

struct CPedActorComponent
{
	void* m_VTable;                    // 0x0000 (0x1465ABDF0, 49 slots)
	char m_Pad0008[0x478];             // 0x0008
	std::uint32_t m_State480;          // 0x0480
};
static_assert(offsetof(CPedActorComponent, m_VTable) == 0x00);
static_assert(offsetof(CPedActorComponent, m_State480) == 0x480);

struct CPedActorProxy7
{
	void* m_VTable;                    // 0x0000 (0x1465ADA20, 24 slots)
	char m_Pad0008[0x58];              // 0x0008
	void* m_OwnerActorSlot;            // 0x0060
};
static_assert(offsetof(CPedActorProxy7, m_VTable) == 0x00);
static_assert(offsetof(CPedActorProxy7, m_OwnerActorSlot) == 0x60);

class CPedActorSlot
{
public:
	void* m_VTable;                    // 0x0000 (0x1465AD820, 11 slots)
	char m_Pad0008[0x08];              // 0x0008
	std::uint16_t m_SlotType;          // 0x0010
	char m_Pad0012[0x123E];            // 0x0012
	CPedActorComponent* m_Component;   // 0x1250
	char m_Pad1258[0x89];              // 0x1258
	std::uint8_t m_ReadyFlag;          // 0x12E1
	char m_Pad12E2[0x06];              // 0x12E2
	std::uint8_t m_BusyFlags;          // 0x12E8 (bit 0 = busy)
	char m_Pad12E9[0x07];              // 0x12E9
	CPedActorProxy7* m_Proxy7;         // 0x12F0 (type == 7)
};
static_assert(offsetof(CPedActorSlot, m_VTable) == 0x00);
static_assert(offsetof(CPedActorSlot, m_SlotType) == 0x10);
static_assert(offsetof(CPedActorSlot, m_Component) == 0x1250);
static_assert(offsetof(CPedActorSlot, m_ReadyFlag) == 0x12E1);
static_assert(offsetof(CPedActorSlot, m_BusyFlags) == 0x12E8);
static_assert(offsetof(CPedActorSlot, m_Proxy7) == 0x12F0);

struct CPedSpawnArchetype
{
	char m_Pad0000[0x99];              // 0x0000
	std::uint8_t m_ModelKindBits;      // 0x0099 ((val & 7) == 6 for Ped)
	char m_Pad009A[0x192];             // 0x009A
	std::uint32_t m_SpawnZOffsetHash;  // 0x022C
	char m_Pad0230[0x114];             // 0x0230
	std::uint8_t m_ModelState;         // 0x0344 (7 = invalid/unloaded)
	char m_Pad0345[0x03];              // 0x0345
	std::uint32_t m_ArchetypeId;       // 0x0348
	char m_Pad034C[0x2C];              // 0x034C
	void* m_StreamingResource;         // 0x0378
};
static_assert(offsetof(CPedSpawnArchetype, m_ModelKindBits) == 0x99);
static_assert(offsetof(CPedSpawnArchetype, m_SpawnZOffsetHash) == 0x22C);
static_assert(offsetof(CPedSpawnArchetype, m_ModelState) == 0x344);
static_assert(offsetof(CPedSpawnArchetype, m_ArchetypeId) == 0x348);
static_assert(offsetof(CPedSpawnArchetype, m_StreamingResource) == 0x378);

struct CPedAsyncSpawnEntry
{
	std::uint32_t m_RequestId;         // 0x0000 (0xFFFFFFFF = empty)
	std::uint32_t m_Pad0004;           // 0x0004
	void* m_Callback;                  // 0x0008
	std::uint8_t m_bCompleted;         // 0x0010
	char m_Pad0011[0x17];              // 0x0011
};
static_assert(sizeof(CPedAsyncSpawnEntry) == 0x28);
static_assert(offsetof(CPedAsyncSpawnEntry, m_Callback) == 0x08);
static_assert(offsetof(CPedAsyncSpawnEntry, m_bCompleted) == 0x10);

class CPedPopulation
{
public:
	static constexpr bool kHasVTable = false;

	std::uint32_t m_LockState;         // 0x0000 (rw spinlock)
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
	std::uint32_t m_Pad0064;           // 0x0064
	CPedAsyncSpawnEntry* m_Entries;    // 0x0068 (stride 0x28)
	char m_QueueArray70[0x10];         // 0x0070
	std::uint32_t m_Field80;           // 0x0080
	std::uint32_t m_QueueMode84;       // 0x0084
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
static_assert(sizeof(CPedPopulation) == 0xD8);
static_assert(offsetof(CPedPopulation, m_LockState) == 0x00);
static_assert(offsetof(CPedPopulation, m_WaiterState) == 0x08);
static_assert(offsetof(CPedPopulation, m_PendingCount) == 0x18);
static_assert(offsetof(CPedPopulation, m_Capacity) == 0x1C);
static_assert(offsetof(CPedPopulation, m_MapBucketCount) == 0x60);
static_assert(offsetof(CPedPopulation, m_Entries) == 0x68);
static_assert(offsetof(CPedPopulation, m_QueueMode84) == 0x84);
static_assert(offsetof(CPedPopulation, m_ActiveFlag88) == 0x88);
static_assert(offsetof(CPedPopulation, m_TrackingArrayC8) == 0xC8);

namespace CPedFactoryGlobals
{
	// Singletons & pools
	inline constexpr std::uint32_t kPedPopulationRva = 0xAAD3CD0u;         // CPedPopulation* (0xD8, non-virtual)
	inline constexpr std::uint32_t kAsyncPedPoolRva = 0x9299748u;          // fwEntityHandlePool* (cfg 0x69497B33, elem 0x600)
	inline constexpr std::uint32_t kAsyncPedPoolConfigHash = 0x69497B33u;  // fwConfigManager hash
	inline constexpr std::uint32_t kAsyncPedPoolElemSize = 0x600u;         // element size
	inline constexpr std::uint32_t kPedActorPoolRva = 0x99FCB70u;          // 0x1330-byte CPedActorSlot pool
	inline constexpr std::uint32_t kPedZOffsetHashCountRva = 0xA9E88F8u;   // uint32_t bucket count
	inline constexpr std::uint32_t kPedZOffsetHashBucketsRva = 0xA9E88F0u; // void** buckets
	inline constexpr std::uint32_t kWorldResourceCountRva = 0x98C1840u;    // uint32_t bucket count
	inline constexpr std::uint32_t kWorldResourceTableRva = 0x98C1848u;    // CPedSpawnArchetype* hash table
	inline constexpr std::uint32_t kWorldResourceLockRva = 0x98C1878u;     // spinlock protecting kWorldResourceTableRva

	// Functions & native handlers
	inline constexpr std::uint32_t kInitAllPopulationsFnRva = 0x5B5CA70u;  // initializes CPed/CVehicle/CObjectPopulation
	inline constexpr std::uint32_t kPedPopulationCtorFnRva = 0x5B5CAF0u;   // CPedPopulation::CPedPopulation (no vptr)
	inline constexpr std::uint32_t kAsyncPedPoolInitFnRva = 0x5B5CBD0u;    // allocates g_AsyncPedPool (0x600 stride)
	inline constexpr std::uint32_t kGetWorldStreamingResFnRva = 0x0A54D90u;// returns current CPedSpawnArchetype::m_StreamingResource
	inline constexpr std::uint32_t kLookupWorldResourceFnRva = 0x4F61F30u; // CPedSpawnArchetype* (*)(uint32_t archetypeId)
	inline constexpr std::uint32_t kIsPedSpawnPendingFnRva = 0x24A6400u;   // bool CPedPopulation::IsEntryPending(int32 id)
	inline constexpr std::uint32_t kPedHandleAllocFnRva = 0x24A5CF0u;      // allocates from g_PedHandlePool (0x14ABB6918)
	inline constexpr std::uint32_t kPedHandleFreeFnRva = 0x24A5ED0u;       // frees ped handle & notifies queue
	inline constexpr std::uint32_t kAcquireActorSlotFnRva = 0x1AE88A0u;    // CPedActorSlot* (*)(uint32_t type, bool flag)
	inline constexpr std::uint32_t kPedActorSlotCtorFnRva = 0x1A02C90u;    // sets CPedActorSlot vtable 0x1465AD820
	inline constexpr std::uint32_t kCreatePedAsyncHandlerRva = 0x4BC8CF0u; // VI_CREATE_PED_ASYNC native handler
	inline constexpr std::uint32_t kCreatePedCoreFnRva = 0x115B2F0u;       // async ped spawn scheduler
	inline constexpr std::uint32_t kDeletePedHandlerRva = 0x4BC9280u;      // DELETE_PED native handler
	inline constexpr std::uint32_t kDeletePedCoreFnRva = 0x1A23380u;       // ped deletion core

	// VTables
	inline constexpr std::uint32_t kPedActorSlotVTableRva = 0x65AD820u;    // 11 slots
	inline constexpr std::uint32_t kPedActorComponentVTableRva = 0x65ABDF0u; // 49 slots
	inline constexpr std::uint32_t kPedActorProxy7VTableRva = 0x65ADA20u;  // 24 slots
	inline constexpr std::uint32_t kNetPedWrapperVTableRva = 0x66DE130u;   // 275 slots (pool 0x14AB56668)
	inline constexpr std::uint32_t kNetEntityWrapperBaseVTableRva = 0x640B520u; // base vtable
}
