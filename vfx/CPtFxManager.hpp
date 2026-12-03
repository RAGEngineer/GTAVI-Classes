#pragma once

#include <cstddef>
#include <cstdint>

struct ptfxQueuedType0
{
	float m_Vec00[4];                  // 0x0000
	float m_Vec10[4];                  // 0x0010
	float m_Vec20[4];                  // 0x0020
	std::uint32_t m_Flags30;           // 0x0030
	float m_Scale;                     // 0x0034
	float m_Duration;                  // 0x0038
	char m_Pad003C[0x08];              // 0x003C
	std::uint32_t m_EffectId;          // 0x0044 (from CPtFxQueue::m_NextEffectId)
	std::int32_t m_OwnerTag;           // 0x0048 (-1 sentinel)
	std::uint8_t m_Flag4C;             // 0x004C
	std::uint8_t m_Flag4D;             // 0x004D
	std::uint16_t m_Pad4E;             // 0x004E
};
static_assert(sizeof(ptfxQueuedType0) == 0x50);
static_assert(offsetof(ptfxQueuedType0, m_Scale) == 0x34);
static_assert(offsetof(ptfxQueuedType0, m_Duration) == 0x38);
static_assert(offsetof(ptfxQueuedType0, m_EffectId) == 0x44);
static_assert(offsetof(ptfxQueuedType0, m_OwnerTag) == 0x48);

struct ptfxQueuedType2
{
	float m_Vec00[4];                  // 0x0000
	float m_Vec10[4];                  // 0x0010
	float m_Scale;                     // 0x0020
	float m_Duration;                  // 0x0024
	float m_Alpha;                     // 0x0028
	char m_Pad002C[0x08];              // 0x002C
	std::uint32_t m_EffectId;          // 0x0034
	std::int32_t m_OwnerTag;           // 0x0038
	std::uint8_t m_Flag3C;             // 0x003C
	char m_Pad003D[0x03];              // 0x003D
};
static_assert(sizeof(ptfxQueuedType2) == 0x40);
static_assert(offsetof(ptfxQueuedType2, m_Scale) == 0x20);
static_assert(offsetof(ptfxQueuedType2, m_Alpha) == 0x28);
static_assert(offsetof(ptfxQueuedType2, m_EffectId) == 0x34);
static_assert(offsetof(ptfxQueuedType2, m_OwnerTag) == 0x38);

class CPtFxQueue
{
public:
	char m_Pad0000[0x34];              // 0x0000
	std::uint32_t m_NextEffectId;      // 0x0034
	char m_Pad0038[0x10];              // 0x0038
	std::uint32_t m_ActiveSlotType;    // 0x0048
	std::uint32_t m_Type0Count;        // 0x004C (max 8)
	ptfxQueuedType0 m_Type0[8];        // 0x0050 (0x280 bytes)
	std::uint32_t m_Type1Count;        // 0x02D0 (max 8)
	char m_Pad02D4[0x0C];              // 0x02D4
	ptfxQueuedType0 m_Type1[8];        // 0x02E0 (0x280 bytes)
	std::uint32_t m_Type2Count;        // 0x0560 (max 8)
	char m_Pad0564[0x0C];              // 0x0564
	ptfxQueuedType2 m_Type2[8];        // 0x0570 (0x200 bytes)
};
static_assert(offsetof(CPtFxQueue, m_NextEffectId) == 0x34);
static_assert(offsetof(CPtFxQueue, m_Type0Count) == 0x4C);
static_assert(offsetof(CPtFxQueue, m_Type0) == 0x50);
static_assert(offsetof(CPtFxQueue, m_Type1Count) == 0x2D0);
static_assert(offsetof(CPtFxQueue, m_Type1) == 0x2E0);
static_assert(offsetof(CPtFxQueue, m_Type2Count) == 0x560);
static_assert(offsetof(CPtFxQueue, m_Type2) == 0x570);

class CPtFxRuntimeMgr
{
public:
	void* m_VTable;                    // 0x0000 (0x1462B0740, 9 slots)
	char m_Pad0008[0x40];              // 0x0008
	std::uint64_t m_SlotHeader48;      // 0x0048
	std::uint16_t m_SlotCount50;       // 0x0050
	char m_Pad0052[0x0A];              // 0x0052
	std::uint32_t m_Field5C;           // 0x005C
	char m_Pad0060[0x10];              // 0x0060
	std::uint32_t m_Field70;           // 0x0070
	char m_Pad0074[0x03];              // 0x0074
	std::uint8_t m_Flag77;             // 0x0077
	void* m_SecondaryVTable;           // 0x0078 (0x1462B07C0, 15 slots)
	char m_Pad0080[0x40];              // 0x0080
	std::uint64_t m_SlotHeaderC0;      // 0x00C0
	std::uint16_t m_SlotCountC8;       // 0x00C8
	char m_Pad00CA[0x0A];              // 0x00CA
	std::uint32_t m_FieldD4;           // 0x00D4
	std::uint64_t m_StateD8;           // 0x00D8
	std::uint64_t m_StateE0;           // 0x00E0
	std::uint32_t m_FieldE8;           // 0x00E8
	char m_Pad00EC[0x08];              // 0x00EC
	std::uint32_t m_CapacityF4;        // 0x00F4
};
static_assert(sizeof(CPtFxRuntimeMgr) == 0xF8);
static_assert(offsetof(CPtFxRuntimeMgr, m_VTable) == 0x00);
static_assert(offsetof(CPtFxRuntimeMgr, m_SlotCount50) == 0x50);
static_assert(offsetof(CPtFxRuntimeMgr, m_SecondaryVTable) == 0x78);
static_assert(offsetof(CPtFxRuntimeMgr, m_SlotCountC8) == 0xC8);
static_assert(offsetof(CPtFxRuntimeMgr, m_StateD8) == 0xD8);
static_assert(offsetof(CPtFxRuntimeMgr, m_CapacityF4) == 0xF4);

class CPtFxInstance
{
public:
	void* m_VTable;                    // 0x0000 (0x146203020, 141 slots)
	char m_Pad0008[0x354];             // 0x0008
	float m_Alpha;                     // 0x035C
	char m_Pad0360[0x34];              // 0x0360
	float m_Scale;                     // 0x0394
	char m_Pad0398[0x08];              // 0x0398
	float m_EvolutionParam[4];         // 0x03A0
	char m_Pad03B0[0x0C];              // 0x03B0
	std::uint32_t m_ColourFlags;       // 0x03BC (mask 0xFFE7FFFF)
	char m_Pad03C0[0x888];             // 0x03C0
	std::uint16_t m_HalfColourRGBA[4]; // 0x0C48 (FP16 color)
};
static_assert(offsetof(CPtFxInstance, m_VTable) == 0x00);
static_assert(offsetof(CPtFxInstance, m_Alpha) == 0x35C);
static_assert(offsetof(CPtFxInstance, m_Scale) == 0x394);
static_assert(offsetof(CPtFxInstance, m_EvolutionParam) == 0x3A0);
static_assert(offsetof(CPtFxInstance, m_ColourFlags) == 0x3BC);
static_assert(offsetof(CPtFxInstance, m_HalfColourRGBA) == 0xC48);

class CPtFxLoopedHost
{
public:
	char m_Pad0000[0x18];              // 0x0000
	std::uint32_t m_HashBucketCount;   // 0x0018
	std::uint32_t m_Pad001C;           // 0x001C
	void* m_AssetBuckets;              // 0x0020
	char m_Pad0028[0x30];              // 0x0028
	void* m_PendingRequest;            // 0x0058
	char m_RingEntries[8 * 0xA0];      // 0x0060 (stride 0xA0)
	std::uint32_t m_RingHead;          // 0x0560
	std::uint32_t m_RingTail;          // 0x0564
	std::uint32_t m_RingCount;         // 0x0568 (max 8)
};
static_assert(offsetof(CPtFxLoopedHost, m_HashBucketCount) == 0x18);
static_assert(offsetof(CPtFxLoopedHost, m_AssetBuckets) == 0x20);
static_assert(offsetof(CPtFxLoopedHost, m_PendingRequest) == 0x58);
static_assert(offsetof(CPtFxLoopedHost, m_RingEntries) == 0x60);
static_assert(offsetof(CPtFxLoopedHost, m_RingHead) == 0x560);
static_assert(offsetof(CPtFxLoopedHost, m_RingTail) == 0x564);
static_assert(offsetof(CPtFxLoopedHost, m_RingCount) == 0x568);

namespace CPtFxGlobals
{
	inline constexpr std::uint32_t kPtFxQueuePtrRva = 0x9AAE570u;               // CPtFxQueue*
	inline constexpr std::uint32_t kPtFxLoopedHostPtrRva = 0x875B5A0u;          // CPtFxLoopedHost*
	inline constexpr std::uint32_t kPtFxRuntimeMgrPtrRva = 0xAB6C898u;          // CPtFxRuntimeMgr* (0xF8 bytes)
	inline constexpr std::uint32_t kPtFxEffectBankPtrRva = 0x9DF7870u;          // 0x8CF8-byte effect bank
	inline constexpr std::uint32_t kSelectedPtfxAssetHashRva = 0x92D793Cu;      // uint32_t JOAAT set by USE_PARTICLE_FX_ASSET
	inline constexpr std::uint32_t kPtFxAssetLockRva = 0xAAD44E0u;              // spinlock
	inline constexpr std::uint32_t kPtFxAssetMapSlotsRva = 0x7BBAA18u;          // slot array ptr
	inline constexpr std::uint32_t kPtFxAssetMapBucketsRva = 0x7BBAA28u;        // bucket index ptr
	inline constexpr std::uint32_t kPtFxAssetMapBucketCountRva = 0x7BBAA30u;    // uint32_t bucket count

	inline constexpr std::uint32_t kInitPtFxRuntimeMgrFnRva = 0x5BD9220u;       // initializes CPtFxRuntimeMgr singleton
	inline constexpr std::uint32_t kPtFxRuntimeMgrCtorFnRva = 0x5BD92C0u;       // sets dual vtables 0x1462B0740 & 0x1462B07C0
	inline constexpr std::uint32_t kUseParticleFxAssetHandlerRva = 0x3C18490u;
	inline constexpr std::uint32_t kRequestNamedPtfxHandlerRva = 0x4469F80u;
	inline constexpr std::uint32_t kHasNamedPtfxLoadedHandlerRva = 0x4469640u;
	inline constexpr std::uint32_t kRemoveNamedPtfxHandlerRva = 0x4469D90u;

	// VTables
	inline constexpr std::uint32_t kPtFxRuntimeMgrPrimaryVTableRva = 0x62B0740u;   // 9 slots
	inline constexpr std::uint32_t kPtFxRuntimeMgrSecondaryVTableRva = 0x62B07C0u; // 15 slots
	inline constexpr std::uint32_t kPtFxInstVTableRva = 0x6203020u;                // 141 slots
}
