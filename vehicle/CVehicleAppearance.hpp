#pragma once

#include <cstddef>
#include <cstdint>

class CVehicleAppearanceComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x16u;

	char m_Pad0000[0x10];              // 0x0000
};

class CVehicleSirenComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x1Cu;

	char m_Pad0000[0x60];              // 0x0000
	std::uint8_t m_SirenState;         // 0x0060
};
static_assert(offsetof(CVehicleSirenComponent, m_SirenState) == 0x60);

class CVehicleCustomizationComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x1Eu;

	char m_Pad0000[0x2E0];             // 0x0000
	std::uint32_t m_PaintOrKitHash;    // 0x02E0
	char m_Pad02E4[0x188];             // 0x02E4
	std::uint32_t m_ModSlotCount;      // 0x046C
	std::uint32_t* m_ModSlotHashes;    // 0x0470
};
static_assert(offsetof(CVehicleCustomizationComponent, m_PaintOrKitHash) == 0x2E0);
static_assert(offsetof(CVehicleCustomizationComponent, m_ModSlotCount) == 0x46C);
static_assert(offsetof(CVehicleCustomizationComponent, m_ModSlotHashes) == 0x470);

class CVehicleFlagsComponent
{
public:
	static constexpr std::uint32_t kGroupDescriptorSlotOffset = 0x56u;

	char m_Pad0000[0xE0];              // 0x0000
	std::uint8_t m_StealFlags;         // 0x00E0 (bit 3 = IsStolen)

	bool IsStolen() const noexcept { return (m_StealFlags & 0x08u) != 0; }
};
static_assert(offsetof(CVehicleFlagsComponent, m_StealFlags) == 0xE0);

class CVehicleSecondaryRuntimeComponent
{
public:
	char m_Pad0000[0x198];             // 0x0000
	std::uint8_t m_StateByte;          // 0x0198
};
static_assert(offsetof(CVehicleSecondaryRuntimeComponent, m_StateByte) == 0x198);
