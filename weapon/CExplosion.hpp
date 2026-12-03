#pragma once

#include "../entity/fwEntity.hpp"
#include <cstddef>
#include <cstdint>

struct CExplosionArgs
{
	std::int32_t m_ExplosionTag;       // 0x0000
	char m_Pad0004[0x0C];              // 0x0004
	float m_Position[4];               // 0x0010
	float m_Direction[4];              // 0x0020 (0x20..0x2F, overlapped up to 0x3B)
	char m_Pad0030[0x0C];              // 0x0030
	float m_SizeScale;                 // 0x003C (default 1.0f)
	float m_Unused0040;                // 0x0040
	std::uint32_t m_AttachBoneTag;     // 0x0044
	float m_CameraShake;               // 0x0048
	float m_CamShakeRollOff;           // 0x004C
	std::uint32_t m_Flags0050;         // 0x0050
	std::uint8_t m_bMakeSound;         // 0x0054
	std::uint8_t m_bInvisible;         // 0x0055
	char m_Pad0056[0x0A];              // 0x0056
	float m_Vec0060[4];                // 0x0060
	float m_Vec0070[4];                // 0x0070
	std::uint32_t m_CamShakeNameHash;  // 0x0080
	std::uint32_t m_WeaponHash;        // 0x0084 (0xFFFFFFFF default)
	std::uint32_t m_VfxTagHash;        // 0x0088 (0xFFFFFFFF default)
	std::uint32_t m_Pad008C;           // 0x008C
	std::uint64_t m_SubHeader0090;     // 0x0090
	char m_Pad0098[0x10];              // 0x0098
	std::uint32_t m_SubFlags00A8;      // 0x00A8 (0xFFFCFFFF default)
	std::uint32_t m_Pad00AC;           // 0x00AC
	std::uint32_t m_SubPad00B0;        // 0x00B0
	std::uint32_t m_SubIds00B4[4];     // 0x00B4 (-1 default)
	std::uint32_t m_SubCount00C4;      // 0x00C4 (8 default)
	char m_Pad00C8[0x44];              // 0x00C8
	float m_Scale010C;                 // 0x010C (1.0f default)
	std::uint32_t m_Pad0110;           // 0x0110
	float m_Scale0114;                 // 0x0114 (1.0f default)
	char m_Pad0118[0x08];              // 0x0118
	std::uint64_t m_SubPtr0120;        // 0x0120
	std::uint8_t m_SubFlag0128;        // 0x0128 (0xFF default)
	char m_Pad0129[0x0E];              // 0x0129
	std::uint8_t m_ActiveFlag0137;     // 0x0137
	char m_Pad0138[0x04];              // 0x0138
	std::uint32_t m_EndSentinel013C;   // 0x013C (0xFFFFFFFF)
};
static_assert(sizeof(CExplosionArgs) == 0x140);
static_assert(offsetof(CExplosionArgs, m_Position) == 0x10);
static_assert(offsetof(CExplosionArgs, m_SizeScale) == 0x3C);
static_assert(offsetof(CExplosionArgs, m_CameraShake) == 0x48);
static_assert(offsetof(CExplosionArgs, m_bMakeSound) == 0x54);
static_assert(offsetof(CExplosionArgs, m_bInvisible) == 0x55);
static_assert(offsetof(CExplosionArgs, m_WeaponHash) == 0x84);
static_assert(offsetof(CExplosionArgs, m_VfxTagHash) == 0x88);
static_assert(offsetof(CExplosionArgs, m_SubHeader0090) == 0x90);
static_assert(offsetof(CExplosionArgs, m_SubFlags00A8) == 0xA8);
static_assert(offsetof(CExplosionArgs, m_SubCount00C4) == 0xC4);
static_assert(offsetof(CExplosionArgs, m_ActiveFlag0137) == 0x137);
static_assert(offsetof(CExplosionArgs, m_EndSentinel013C) == 0x13C);

struct phExplosionInst
{
	void* m_VTable;                    // 0x0000 (0x14651CCC0 for base, 0x14651C380 for phGtaExplosionInst)
	char m_Pad0008[0x48];              // 0x0008
	float m_Vec0050[4];                // 0x0050
	float m_Vec0060[4];                // 0x0060
	float m_Vec0070[4];                // 0x0070
	char m_Pad0080[0x5C];              // 0x0080
	std::uint32_t m_HandleDCLo;        // 0x00DC (-1 sentinel)
	std::uint32_t m_HandleDCHi;        // 0x00E0
	std::uint32_t m_Field00E4Lo;       // 0x00E4
	std::uint32_t m_Field00E4Hi;       // 0x00E8
	std::uint32_t m_SequenceId;        // 0x00EC (31-bit sequence)
	std::uint8_t m_Flags00F0;          // 0x00F0
	char m_Pad00F1[0x07];              // 0x00F1
	std::uint32_t m_Sentinels00F8[4];  // 0x00F8 (-1 default)
	std::uint64_t m_State0108;         // 0x0108
	std::uint64_t m_State0110;         // 0x0110
	std::uint32_t m_Field0118;         // 0x0118
	char m_Pad011C[0x08];              // 0x011C
	std::uint32_t m_Param0124;         // 0x0124
	std::uint32_t m_Pad0128;           // 0x0128
	std::int32_t m_Sentinel012C;       // 0x012C (-1 default)
	char m_Pad0130[0x10];              // 0x0130
};
static_assert(sizeof(phExplosionInst) == 0x140);
static_assert(offsetof(phExplosionInst, m_Vec0050) == 0x50);
static_assert(offsetof(phExplosionInst, m_HandleDCLo) == 0xDC);
static_assert(offsetof(phExplosionInst, m_SequenceId) == 0xEC);
static_assert(offsetof(phExplosionInst, m_Flags00F0) == 0xF0);
static_assert(offsetof(phExplosionInst, m_State0108) == 0x108);
static_assert(offsetof(phExplosionInst, m_Param0124) == 0x124);
static_assert(offsetof(phExplosionInst, m_Sentinel012C) == 0x12C);

class phGtaExplosionInst
{
public:
	void* m_VTable;                    // 0x0000 (0x14651C380, 160 slots)
	char m_Pad0008[0x13];              // 0x0008
	std::uint8_t m_Flags001B;          // 0x001B (bit 0x40)
	std::uint8_t m_Flags001C;          // 0x001C (bit 0x08)
	char m_Pad001D[0x1B];              // 0x001D
	rage::fwEntity* m_ExplodingEntity; // 0x0038
	char m_Pad0040[0x08];              // 0x0040
	rage::fwEntity* m_OwnerEntity;     // 0x0048
	float m_StartTimeOrParam;          // 0x0050
	float m_EndTimeOrParam;            // 0x0054
	char m_Pad0058[0xFC];              // 0x0058
	std::uint8_t m_Flags0154;          // 0x0154 (bit 0x01)
	std::uint8_t m_SpawnFlag0155;      // 0x0155
	std::uint8_t m_ActivationState;    // 0x0156 (1 or 2)
	char m_Pad0157[0x235];             // 0x0157
	float m_RadiusFactor;              // 0x038C
	float m_ForceScale;                // 0x0390
	float m_DecayRates[2];             // 0x0394
	float m_RadiusDenom;               // 0x039C
};
static_assert(offsetof(phGtaExplosionInst, m_Flags001B) == 0x1B);
static_assert(offsetof(phGtaExplosionInst, m_Flags001C) == 0x1C);
static_assert(offsetof(phGtaExplosionInst, m_ExplodingEntity) == 0x38);
static_assert(offsetof(phGtaExplosionInst, m_OwnerEntity) == 0x48);
static_assert(offsetof(phGtaExplosionInst, m_StartTimeOrParam) == 0x50);
static_assert(offsetof(phGtaExplosionInst, m_EndTimeOrParam) == 0x54);
static_assert(offsetof(phGtaExplosionInst, m_Flags0154) == 0x154);
static_assert(offsetof(phGtaExplosionInst, m_SpawnFlag0155) == 0x155);
static_assert(offsetof(phGtaExplosionInst, m_ActivationState) == 0x156);
static_assert(offsetof(phGtaExplosionInst, m_RadiusFactor) == 0x38C);
static_assert(offsetof(phGtaExplosionInst, m_RadiusDenom) == 0x39C);

namespace CExplosionGlobals
{
	inline constexpr std::uint32_t kExplosionPoolLockRva = 0xABBF350u;       // spinlock protecting kExplosionPoolRva
	inline constexpr std::uint32_t kExplosionPoolRva = 0xABBF370u;           // rage::fwBasePool* bitset pool
	inline constexpr std::uint32_t kExplosionTrackerLockRva = 0xA95DEB8u;    // tracker lock
	inline constexpr std::uint32_t kExplosionSeqCounterRva = 0x9DD71A8u;     // uint32_t sequence counter
	inline constexpr std::uint32_t kPhExplosionInstCtorFnRva = 0x53511F0u;   // phExplosionInst::phExplosionInst
	inline constexpr std::uint32_t kPhGtaExplosionInstCtorFnRva = 0x0A845F0u;// phGtaExplosionInst::phGtaExplosionInst
	inline constexpr std::uint32_t kAddExplosionHandlerRva = 0x3C04930u;     // ADD_EXPLOSION native handler
	inline constexpr std::uint32_t kAddOwnedExplosionHandlerRva = 0x3C04BB0u;// ADD_OWNED_EXPLOSION native handler
	inline constexpr std::uint32_t kAddExplosionCoreFnRva = 0x593BE00u;      // unowned explosion builder
	inline constexpr std::uint32_t kAddOwnedExplosionCoreFnRva = 0x3C38540u; // owned explosion builder
	inline constexpr std::uint32_t kInitExplosionArgsFnRva = 0x1C58060u;     // CExplosionArgs ctor
	inline constexpr std::uint32_t kRegisterExplosionOwnerFnRva = 0x5302DC0u;// attaches explosion inst to owner/pool

	// VTables
	inline constexpr std::uint32_t kPhExplosionInstVTableRva = 0x651CCC0u;   // 151 slots
	inline constexpr std::uint32_t kPhGtaExplosionInstVTableRva = 0x651C380u;// 160 slots
}
