#pragma once

#include <cstddef>
#include <cstdint>

class CVehicleSeatLayout
{
public:
	char m_Pad0000[0x83D];             // 0x0000
	std::uint8_t m_MaxSeats;           // 0x083D (max passengers = m_MaxSeats - 1)
};
static_assert(offsetof(CVehicleSeatLayout, m_MaxSeats) == 0x83D);

class CVehicleSeatManager
{
public:
	static constexpr std::uint32_t kMaxSeatSlots = 16u;
	static constexpr std::uint32_t kInvalidOccupantHandle = 0x1FFFFu;

	char m_Pad0000[0x44];                              // 0x0000
	std::uint32_t m_SeatOccupantHandles[kMaxSeatSlots]; // 0x0044 (indexed by seatIdx + 1)

	std::uint32_t GetOccupantHandle(std::uint32_t slotIndex) const noexcept
	{
		if (slotIndex >= kMaxSeatSlots)
			return kInvalidOccupantHandle;
		return m_SeatOccupantHandles[slotIndex];
	}
};
static_assert(offsetof(CVehicleSeatManager, m_SeatOccupantHandles) == 0x44);
static_assert(sizeof(CVehicleSeatManager) == 0x84);

class CVehicleOccupancyComponent
{
public:
	static constexpr std::uint32_t kGroupDescriptorSlotOffset = 0x77u;

	char m_Pad0000[0x08];              // 0x0000
	CVehicleSeatLayout* m_SeatLayout;  // 0x0008
	char m_Pad0010[0x30];              // 0x0010
	CVehicleSeatManager m_SeatManager; // 0x0040 (occupant handles at +0x84)
	char m_Pad00C4[0xE88];             // 0x00C4
	std::uint32_t m_DoorLockStatus;    // 0x0F4C

	std::uint32_t GetMaxPassengers() const noexcept
	{
		return (m_SeatLayout && m_SeatLayout->m_MaxSeats > 0) ? (m_SeatLayout->m_MaxSeats - 1u) : 0u;
	}
};
static_assert(offsetof(CVehicleOccupancyComponent, m_SeatLayout) == 0x08);
static_assert(offsetof(CVehicleOccupancyComponent, m_SeatManager) == 0x40);
static_assert(offsetof(CVehicleOccupancyComponent, m_DoorLockStatus) == 0xF4C);
