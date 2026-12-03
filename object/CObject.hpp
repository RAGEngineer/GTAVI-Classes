#pragma once

#include "../entity/fwEntity.hpp"
#include <cstddef>
#include <cstdint>

class CObject : public rage::fwEntity
{
public:
	char m_Pad0100[0x02];              // 0x0100
	std::uint8_t m_ObjectFlags1;       // 0x0102

	std::uint32_t GetObjectFlags0() const noexcept
	{
		return *reinterpret_cast<const std::uint32_t*>(reinterpret_cast<const std::uint8_t*>(this) + 0xB4);
	}

	std::uint32_t GetObjectRefId() const noexcept
	{
		return *reinterpret_cast<const std::uint32_t*>(reinterpret_cast<const std::uint8_t*>(this) + 0xCC);
	}

	std::uint32_t GetSecondaryPoolHandle() const noexcept
	{
		return *reinterpret_cast<const std::uint32_t*>(reinterpret_cast<const std::uint8_t*>(this) + 0xD0);
	}
};
static_assert(offsetof(CObject, m_ObjectFlags1) == 0x102);

struct CObjectCommitNode
{
	void* m_VTable;                    // 0x0000 (0x1466FFBE0, 49 slots)
	char m_Pad0008[0x08];              // 0x0008
	std::uint8_t m_CommitFlags;        // 0x0010
	char m_Pad0011[0x4F];              // 0x0011
	void* m_Ptr60;                     // 0x0060
	char m_Pad0068[0x20];              // 0x0068
	std::int32_t m_Handle88;           // 0x0088 (-1 sentinel)
	char m_Pad008C[0x08];              // 0x008C
	std::int32_t m_Handle94;           // 0x0094 (-1 sentinel)
	std::uint64_t m_Field98;           // 0x0098
};
static_assert(sizeof(CObjectCommitNode) == 0xA0);
static_assert(offsetof(CObjectCommitNode, m_VTable) == 0x00);
static_assert(offsetof(CObjectCommitNode, m_CommitFlags) == 0x10);
static_assert(offsetof(CObjectCommitNode, m_Handle88) == 0x88);
static_assert(offsetof(CObjectCommitNode, m_Handle94) == 0x94);
static_assert(offsetof(CObjectCommitNode, m_Field98) == 0x98);

struct CObjectSubComponent
{
	void* m_VTable;                    // 0x0000 (0x146306770, 20 slots)
	char m_Sub08[0x40];                // 0x0008
	char m_Sub48[0x40];                // 0x0048
	char m_Sub88[0x10];                // 0x0088
};
static_assert(offsetof(CObjectSubComponent, m_VTable) == 0x00);
static_assert(offsetof(CObjectSubComponent, m_Sub08) == 0x08);
static_assert(offsetof(CObjectSubComponent, m_Sub48) == 0x48);
static_assert(offsetof(CObjectSubComponent, m_Sub88) == 0x88);

class CObjectPopulation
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
	void* m_RequestEntries;            // 0x0068 (stride 0x28 per slot)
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
static_assert(sizeof(CObjectPopulation) == 0xD8);
static_assert(offsetof(CObjectPopulation, m_LockState) == 0x00);
static_assert(offsetof(CObjectPopulation, m_WaiterState) == 0x08);
static_assert(offsetof(CObjectPopulation, m_PendingCount) == 0x18);
static_assert(offsetof(CObjectPopulation, m_Capacity) == 0x1C);
static_assert(offsetof(CObjectPopulation, m_MapBucketCount) == 0x60);
static_assert(offsetof(CObjectPopulation, m_RequestEntries) == 0x68);
static_assert(offsetof(CObjectPopulation, m_TrackingArrayC8) == 0xC8);

namespace CObjectGlobals
{
	inline constexpr std::uint32_t kObjectPopulationRva = 0xAAE3868u;        // CObjectPopulation* (0xD8, non-virtual)
	inline constexpr std::uint32_t kAsyncObjectPoolRva = 0x926A9A0u;         // fwEntityHandlePool* (0x1FFFE sentinel)
	inline constexpr std::uint32_t kAsyncObjectPoolElemSize = 0x570u;        // stride 0x570
	inline constexpr std::uint32_t kSecondaryObjectPoolRva = 0xA9EC948u;     // secondary object pool
	inline constexpr std::uint32_t kObjectPopulationCtorFnRva = 0x5B5CE30u;  // CObjectPopulation::CObjectPopulation
	inline constexpr std::uint32_t kObjectCommitCtorFnRva = 0x161BF20u;      // sets CObjectCommitNode vtable 0x1466FFBE0
	inline constexpr std::uint32_t kObjectSubCtorFnRva = 0x161C230u;         // sets CObjectSubComponent vtable 0x146306770
	inline constexpr std::uint32_t kCreateObjectAsyncHandlerRva = 0x4C129C0u;// VI_CREATE_OBJECT_ASYNC native handler
	inline constexpr std::uint32_t kCreateObjectAsyncFnRva = 0x1276FA0u;     // allocates from kAsyncObjectPoolRva
	inline constexpr std::uint32_t kDeleteObjectHandlerRva = 0x4C12DE0u;     // DELETE_OBJECT native handler
	inline constexpr std::uint32_t kDeleteObjectCoreFnRva = 0x1363EA0u;      // object deletion core

	// VTables
	inline constexpr std::uint32_t kObjectCommitVTableRva = 0x66FFBE0u;      // 49 slots
	inline constexpr std::uint32_t kObjectSubVTableRva = 0x6306770u;         // 20 slots
}
