#pragma once

#include <cstddef>
#include <cstdint>

class CPedMeleeData
{
public:
	char m_Pad0000[0x1A0];             // 0x0000
	std::uint32_t m_TargetEntityId;    // 0x01A0
	char m_Pad01A4[0x4C];              // 0x01A4
	std::uint8_t m_MeleeFlags;         // 0x01F0
};
static_assert(offsetof(CPedMeleeData, m_TargetEntityId) == 0x1A0);
static_assert(offsetof(CPedMeleeData, m_MeleeFlags) == 0x1F0);

struct CPedActiveTaskEntry
{
	std::uint16_t m_TaskTypeId;        // +0x00 (e.g. 0x0002, 0x00CF, 0x01BA)
	std::uint16_t m_State;             // +0x02
};
static_assert(sizeof(CPedActiveTaskEntry) == 4);

class CPedTaskComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x46u;

	char m_Pad0000[0x352];                      // 0x0000
	CPedActiveTaskEntry m_ActiveTasks[25];      // 0x0352
	std::uint16_t m_Pad03B6;                    // 0x03B6
	std::int32_t m_ActiveTaskCount;             // 0x03B8
	std::uint32_t m_Pad03BC;                    // 0x03BC
	std::uint64_t m_TaskTreeFlags;              // 0x03C0 (+0x3C0 & 4, +0x3C1 & 0x80, +0x3C7 & 4 / sign bit)
	char m_Pad03C8[0x288];                      // 0x03C8
	CPedMeleeData* m_MeleeData;                 // 0x0650

	bool HasActiveTask(std::uint16_t taskTypeId) const noexcept
	{
		const std::int32_t limit = m_ActiveTaskCount < 25 ? m_ActiveTaskCount : 25;
		for (std::int32_t i = 0; i < limit; ++i)
		{
			if (m_ActiveTasks[i].m_TaskTypeId == taskTypeId)
				return true;
		}
		return false;
	}
};
static_assert(offsetof(CPedTaskComponent, m_ActiveTasks) == 0x352);
static_assert(offsetof(CPedTaskComponent, m_ActiveTaskCount) == 0x3B8);
static_assert(offsetof(CPedTaskComponent, m_TaskTreeFlags) == 0x3C0);
static_assert(offsetof(CPedTaskComponent, m_MeleeData) == 0x650);

class CPedClimbComponent
{
public:
	char m_Pad0000[0x5A1];             // 0x0000
	std::uint8_t m_ClimbFlags;         // 0x05A1 (bit 0 = IsClimbing)

	bool IsClimbing() const noexcept { return (m_ClimbFlags & 0x01u) != 0; }
};
static_assert(offsetof(CPedClimbComponent, m_ClimbFlags) == 0x5A1);
