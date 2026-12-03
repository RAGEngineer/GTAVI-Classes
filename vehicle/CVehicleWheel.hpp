#pragma once

#include <cstddef>
#include <cstdint>

class CWheelTyreHealth
{
public:
	void* m_ModelTyreOwner;            // 0x0000 (fallback [+0x00]+0x10 -> +0x08 max health ptr)
	float* m_MaxHealthPtr;             // 0x0008
	float m_WearAmount;                // 0x0010 (remaining tyre health = *m_MaxHealthPtr - m_WearAmount)
};
static_assert(offsetof(CWheelTyreHealth, m_ModelTyreOwner) == 0x00);
static_assert(offsetof(CWheelTyreHealth, m_MaxHealthPtr) == 0x08);
static_assert(offsetof(CWheelTyreHealth, m_WearAmount) == 0x10);

class CWheel
{
public:
	char m_Pad0000[0xA0];              // 0x0000
	std::uint32_t m_ContactFlags0;     // 0x00A0
	char m_Pad00A4[0x6C];              // 0x00A4
	void* m_SurfaceData0;              // 0x0110
	char m_Pad0118[0x108];             // 0x0118
	std::uint32_t m_ContactFlags1;     // 0x0220
	char m_Pad0224[0x6C];              // 0x0224
	void* m_SurfaceData1;              // 0x0290
	char m_Pad0298[0x1050];            // 0x0298
	CWheelTyreHealth* m_TyreHealth;    // 0x12E8
};
static_assert(offsetof(CWheel, m_ContactFlags0) == 0xA0);
static_assert(offsetof(CWheel, m_SurfaceData0) == 0x110);
static_assert(offsetof(CWheel, m_ContactFlags1) == 0x220);
static_assert(offsetof(CWheel, m_SurfaceData1) == 0x290);
static_assert(offsetof(CWheel, m_TyreHealth) == 0x12E8);

class CVehicleWheelManagerComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x32u;

	char m_Pad0000[0x94];                  // 0x0000
	std::uint32_t m_WheelCount;            // 0x0094
	CWheel** m_Wheels;                     // 0x0098
	std::uint32_t m_WheelStateBits;        // 0x00A0
	std::uint32_t m_WheelFlags;            // 0x00A4
	char m_Pad00A8[0x20];                  // 0x00A8
	std::uint8_t m_BoneToSlotMap[0x16];    // 0x00C8 (wheelBoneId - 0x1E -> slot index or 0xFF)

	CWheel* GetWheelByBoneId(std::uint32_t boneId) const noexcept
	{
		if (boneId < 0x1Eu || boneId > 0x33u || !m_Wheels)
			return nullptr;

		const std::uint8_t slot = m_BoneToSlotMap[boneId - 0x1Eu];
		if (slot == 0xFFu || slot >= m_WheelCount)
			return nullptr;

		return m_Wheels[slot];
	}
};
static_assert(offsetof(CVehicleWheelManagerComponent, m_WheelCount) == 0x94);
static_assert(offsetof(CVehicleWheelManagerComponent, m_Wheels) == 0x98);
static_assert(offsetof(CVehicleWheelManagerComponent, m_WheelStateBits) == 0xA0);
static_assert(offsetof(CVehicleWheelManagerComponent, m_WheelFlags) == 0xA4);
static_assert(offsetof(CVehicleWheelManagerComponent, m_BoneToSlotMap) == 0xC8);
