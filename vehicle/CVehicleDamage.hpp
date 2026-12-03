#pragma once

#include <cstddef>
#include <cstdint>

struct CVehicleHealthZoneEntry
{
	std::uint32_t m_ZoneHash;          // 0xC647B0E0 (engine), 0x7570E9F7 (body), 0x1A5B72CC (petrol tank)
	std::uint32_t m_Pad0004;
	char m_Pad0008[0x10];
};
static_assert(sizeof(CVehicleHealthZoneEntry) == 0x18);

class CVehicleHealthZoneTable
{
public:
	static constexpr std::uint32_t kEngineZoneHash = 0xC647B0E0u;
	static constexpr std::uint32_t kBodyZoneHash = 0x7570E9F7u;
	static constexpr std::uint32_t kPetrolTankZoneHash = 0x1A5B72CCu;

	char m_Pad0000[0x2C];              // 0x0000
	std::uint32_t m_ZoneCount;         // 0x002C
	CVehicleHealthZoneEntry* m_Zones;  // 0x0030
};
static_assert(offsetof(CVehicleHealthZoneTable, m_ZoneCount) == 0x2C);
static_assert(offsetof(CVehicleHealthZoneTable, m_Zones) == 0x30);

class CVehicleEngineComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x12u;

	char m_Pad0000[0x10];              // 0x0000
	std::uint32_t m_EngineFlags;       // 0x0010 (bits 6 / 7)
	std::uint32_t m_Pad0014;           // 0x0014
	std::uint64_t m_State0;            // 0x0018
	std::uint64_t m_Pad0020;           // 0x0020
	std::uint64_t m_State1;            // 0x0028
	char m_Pad0030[0x34];              // 0x0030
	std::uint32_t m_SubCount;          // 0x0064
	std::uint32_t m_Pad0068;           // 0x0068
	void* m_SubPtr;                    // 0x0070

	bool IsEngineBit7Set() const noexcept { return (m_EngineFlags & 0x80u) != 0; }
};
static_assert(offsetof(CVehicleEngineComponent, m_EngineFlags) == 0x10);
static_assert(offsetof(CVehicleEngineComponent, m_State0) == 0x18);
static_assert(offsetof(CVehicleEngineComponent, m_State1) == 0x28);
static_assert(offsetof(CVehicleEngineComponent, m_SubCount) == 0x64);
static_assert(offsetof(CVehicleEngineComponent, m_SubPtr) == 0x70);

class CVehicleEngineRuntimeFlags
{
public:
	char m_Pad0000[0x10];              // 0x0000
	std::uint8_t m_Flags;              // 0x0010 (bit 0 = running)
};
static_assert(offsetof(CVehicleEngineRuntimeFlags, m_Flags) == 0x10);
