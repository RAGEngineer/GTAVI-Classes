#pragma once

#include <cstddef>
#include <cstdint>

class CNetObjEntityBlendComponent
{
public:
	static constexpr std::uintptr_t kEcsGroupDescriptorTableRva = 0x0ABBF3B0u;
	static constexpr std::uintptr_t kGroupSlotByteOffset = 0x4Bu;

	char m_Pad0000[0x00E8];            // 0x0000
	std::uint8_t m_BlendFlags;         // 0x00E8 (bit 3 = 0x08)

	bool UsesLogarithmicBlending() const noexcept { return (m_BlendFlags & 0x08u) != 0u; }
	void SetLogarithmicBlending(bool enabled) noexcept
	{
		if (enabled)
			m_BlendFlags |= 0x08u;
		else
			m_BlendFlags &= static_cast<std::uint8_t>(~0x08u);
	}
};
static_assert(offsetof(CNetObjEntityBlendComponent, m_BlendFlags) == 0xE8);
