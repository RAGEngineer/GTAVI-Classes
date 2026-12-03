#pragma once

#include "rlGamerHandle.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace rage
{
	class rlGamerInfo
	{
	public:
		static constexpr std::uintptr_t kLocalGamerInfoRva = 0x098489C8u;

		std::uint8_t m_PeerAddress[0x10]{}; // 0x0000
		std::uint8_t m_PeerKey[0x20]{};     // 0x0010
		char m_Pad0030[0x0040]{};           // 0x0030
		std::uint32_t m_LocalId70{};        // 0x0070
		std::uint16_t m_Field74{};          // 0x0074
		std::uint16_t m_Pad0076{};          // 0x0076
		std::uint32_t m_LocalId78{};        // 0x0078
		std::uint16_t m_Field7C{};          // 0x007C
		std::uint16_t m_Pad007E{};          // 0x007E
		std::uint16_t m_Field80{};          // 0x0080
		char m_Pad0082[0x0006]{};           // 0x0082
		std::uint64_t m_PeerId{};           // 0x0088
		rlGamerHandle m_GamerHandle{};      // 0x0090
		std::uint32_t m_GamerIndex{};       // 0x00A0
		char m_Pad00A4[0x000C]{};           // 0x00A4
		char m_Pad00B0[0x0009]{};           // 0x00B0
		std::uint8_t m_AccountFlags{};      // 0x00B9
		char m_Name[0x34]{};                // 0x00BA (max 0x34)
		char m_Pad00EE[0x0002]{};           // 0x00EE
	};
	static_assert(offsetof(rlGamerInfo, m_PeerAddress) == 0x00);
	static_assert(offsetof(rlGamerInfo, m_LocalId70) == 0x70);
	static_assert(offsetof(rlGamerInfo, m_LocalId78) == 0x78);
	static_assert(offsetof(rlGamerInfo, m_PeerId) == 0x88);
	static_assert(offsetof(rlGamerInfo, m_GamerHandle) == 0x90);
	static_assert(offsetof(rlGamerInfo, m_GamerIndex) == 0xA0);
	static_assert(offsetof(rlGamerInfo, m_AccountFlags) == 0xB9);
	static_assert(offsetof(rlGamerInfo, m_Name) == 0xBA);
	static_assert(sizeof(rlGamerInfo) == 0xF0);

	class rlPresenceGamer
	{
	public:
		static constexpr std::uintptr_t kLocalPresenceArrayRva = 0x098482B8u;
		static constexpr std::uint32_t kMaxLocalGamers = 4u;

		char m_Pad0000[0x00F0]{};           // 0x0000
		std::uint32_t m_GamerIdF0{};        // 0x00F0
		char m_Pad00F4[0x0050]{};           // 0x00F4
		std::uint8_t m_PresenceFlags{};     // 0x0144 (bit 1 = online/signed-in, bit 2 = active)
		char m_Pad0145[0x000B]{};           // 0x0145

		bool IsSignedInOnline() const noexcept { return (m_PresenceFlags & 0x02u) != 0u; }
		bool IsActiveSlot() const noexcept { return (m_PresenceFlags & 0x04u) != 0u; }
	};
	static_assert(offsetof(rlPresenceGamer, m_GamerIdF0) == 0xF0);
	static_assert(offsetof(rlPresenceGamer, m_PresenceFlags) == 0x144);
	static_assert(sizeof(rlPresenceGamer) == 0x150);

	class rlPresenceClanCache
	{
	public:
		static constexpr std::uintptr_t kMutexRva = 0x071349F0u;
		static constexpr std::uintptr_t kDataRva = 0x07134A10u;
		static constexpr std::uintptr_t kDirtyFlagRva = 0x07134A8Cu;

		rlGamerHandle m_PrimaryHandle{};    // 0x0000
		char m_ClanHeader[0x0020]{};        // 0x0010
		std::uint64_t m_ClanId{};           // 0x0030
		std::uint64_t m_ClanField38{};      // 0x0038
		std::uint32_t m_ClanField40{};      // 0x0040
		std::uint32_t m_ClanMaxCount{};     // 0x0044
		std::uint32_t m_ClanCount{};        // 0x0048
		std::uint8_t m_ClanIdsRaw[0x20]{};  // 0x004C (4-byte aligned array of 64-bit clan IDs)
		std::uint8_t m_Status{};            // 0x006C
		char m_Pad006D[0x0003]{};           // 0x006D

		std::uint64_t GetClanId(std::size_t idx) const noexcept
		{
			if (idx >= 4u)
				return 0u;
			std::uint64_t id = 0u;
			std::memcpy(&id, m_ClanIdsRaw + idx * sizeof(std::uint64_t), sizeof(id));
			return id;
		}
	};
	static_assert(offsetof(rlPresenceClanCache, m_PrimaryHandle) == 0x00);
	static_assert(offsetof(rlPresenceClanCache, m_ClanId) == 0x30);
	static_assert(offsetof(rlPresenceClanCache, m_ClanCount) == 0x48);
	static_assert(offsetof(rlPresenceClanCache, m_ClanIdsRaw) == 0x4C);
	static_assert(offsetof(rlPresenceClanCache, m_Status) == 0x6C);
}
