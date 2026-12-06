#pragma once

#include <cstddef>
#include <cstdint>

class CPedGameplayData
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x20u;

	char m_Pad0000[0x13];              // 0x0000
	std::uint8_t m_ActionFlags;        // 0x0013 (bit 4 = IsReloading)
	char m_Pad0014[0x40];              // 0x0014
	std::uint16_t m_Money;             // 0x0054
	std::uint8_t m_bMoneySet;          // 0x0056

	bool IsReloading() const noexcept { return (m_ActionFlags & 0x10u) != 0; }
};
static_assert(offsetof(CPedGameplayData, m_ActionFlags) == 0x13);
static_assert(offsetof(CPedGameplayData, m_Money) == 0x54);
static_assert(offsetof(CPedGameplayData, m_bMoneySet) == 0x56);

class CPedTraitsSubData
{
public:
	char m_Pad0000[0x118];             // 0x0000
	std::uint32_t m_SubId;             // 0x0118
};
static_assert(offsetof(CPedTraitsSubData, m_SubId) == 0x118);

class CPedTraitsComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x12u;

	char m_Pad0000[0x2B];              // 0x0000
	std::uint8_t m_TraitFlags;         // 0x002B (bit 3 = IsMale)
	char m_Pad002C[0x5C];              // 0x002C
	CPedTraitsSubData* m_SubData;      // 0x0088

	bool IsMale() const noexcept { return (m_TraitFlags & 0x08u) != 0; }
};
static_assert(offsetof(CPedTraitsComponent, m_TraitFlags) == 0x2B);
static_assert(offsetof(CPedTraitsComponent, m_SubData) == 0x88);

class CPedGroupComponent
{
public:
	char m_Pad0000[0x1260];            // 0x0000
	std::uint32_t m_GroupType;         // 0x1260
	char m_Pad1264[0x7C];              // 0x1264
	std::uint8_t m_SlotIndex;          // 0x12E0
	char m_Pad12E1[0x0F];              // 0x12E1
	void* m_GroupPtr;                  // 0x12F0
};
static_assert(offsetof(CPedGroupComponent, m_GroupType) == 0x1260);
static_assert(offsetof(CPedGroupComponent, m_SlotIndex) == 0x12E0);
static_assert(offsetof(CPedGroupComponent, m_GroupPtr) == 0x12F0);

class CPedVehicleComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x47u;

	char m_Pad0000[0x10];              // 0x0000
	std::uint32_t m_VehicleFlags;      // 0x0010 (bit 5 = in vehicle, bit 11 = mount/veh)
	char m_Pad0014[0x538];             // 0x0014
	std::uint8_t m_ExtraFlags;         // 0x054C (bits 4/5)
	char m_Pad054D[0x34B];             // 0x054D
	void* m_CurrentVehicle;            // 0x0898
	char m_Pad08A0[0x08];              // 0x08A0
	void* m_LastVehicle;               // 0x08A8
	char m_Pad08B0[0x38];              // 0x08B0
	void* m_MountOrVehicle;            // 0x08E8

	bool IsInVehicle() const noexcept { return (m_VehicleFlags & (1u << 5)) != 0; }
	bool HasMountOrVehicle() const noexcept { return (m_VehicleFlags & (1u << 11)) != 0; }
};
static_assert(offsetof(CPedVehicleComponent, m_VehicleFlags) == 0x10);
static_assert(offsetof(CPedVehicleComponent, m_ExtraFlags) == 0x54C);
static_assert(offsetof(CPedVehicleComponent, m_CurrentVehicle) == 0x898);
static_assert(offsetof(CPedVehicleComponent, m_LastVehicle) == 0x8A8);
static_assert(offsetof(CPedVehicleComponent, m_MountOrVehicle) == 0x8E8);
