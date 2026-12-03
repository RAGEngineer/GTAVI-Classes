#pragma once

#include <cstddef>
#include <cstdint>

namespace rage
{
	class rlGamerHandle
	{
	public:
		std::uint64_t m_GamerId{};     // 0x0000 (Rockstar / platform account ID)
		std::uint8_t m_Platform{};     // 0x0008 (1 = platform/online service, 3 = Social Club / Rockstar)
		std::uint8_t m_Pad0009[0x07]{}; // 0x0009

		constexpr bool IsValid() const noexcept
		{
			return m_GamerId != 0u && (m_Platform == 1u || m_Platform == 3u);
		}

		constexpr bool operator==(const rlGamerHandle& other) const noexcept
		{
			if (m_Platform != other.m_Platform)
				return false;
			if (!IsValid() && !other.IsValid())
				return true;
			return IsValid() && other.IsValid() && m_GamerId == other.m_GamerId;
		}
	};
	static_assert(sizeof(rlGamerHandle) == 0x10);
	static_assert(offsetof(rlGamerHandle, m_GamerId) == 0x00);
	static_assert(offsetof(rlGamerHandle, m_Platform) == 0x08);
}
