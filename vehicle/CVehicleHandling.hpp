#pragma once

#include <cstddef>
#include <cstdint>

class CHandlingData
{
public:
	char m_Pad0000[0x9C];              // 0x0000
	float m_InitialDriveMaxFlatVel;    // 0x009C
};
static_assert(offsetof(CHandlingData, m_InitialDriveMaxFlatVel) == 0x9C);

class CVehicleHandlingComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x10u;
	static constexpr std::size_t kSubHandlingStride = 0x540u;

	char m_Pad0000[0x08];              // 0x0000
	void* m_OwnerPtr;                  // 0x0008
	std::uint64_t m_TuningHeader;      // 0x0010
	CHandlingData* m_HandlingData;     // 0x0018
	char m_Pad0020[0x6C];              // 0x0020
	float m_MaxSpeedMultiplier;        // 0x008C (multiplier for m_InitialDriveMaxFlatVel)
	char m_Pad0090[0x234];             // 0x0090
	std::uint32_t m_SubHandlingCount;  // 0x02C4
	std::uintptr_t m_SubHandlingArray; // 0x02C8 (stride 0x540)

	float GetEstimatedMaxSpeed() const noexcept
	{
		return m_HandlingData ? (m_MaxSpeedMultiplier * m_HandlingData->m_InitialDriveMaxFlatVel) : 0.0f;
	}

	void* GetSubHandling(std::uint32_t index) const noexcept
	{
		if (!m_SubHandlingArray || index >= m_SubHandlingCount)
			return nullptr;

		return reinterpret_cast<void*>(m_SubHandlingArray + static_cast<std::size_t>(index) * kSubHandlingStride);
	}
};
static_assert(offsetof(CVehicleHandlingComponent, m_OwnerPtr) == 0x08);
static_assert(offsetof(CVehicleHandlingComponent, m_TuningHeader) == 0x10);
static_assert(offsetof(CVehicleHandlingComponent, m_HandlingData) == 0x18);
static_assert(offsetof(CVehicleHandlingComponent, m_MaxSpeedMultiplier) == 0x8C);
static_assert(offsetof(CVehicleHandlingComponent, m_SubHandlingCount) == 0x2C4);
static_assert(offsetof(CVehicleHandlingComponent, m_SubHandlingArray) == 0x2C8);
