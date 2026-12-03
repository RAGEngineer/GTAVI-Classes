#pragma once

#include <cstdint>

namespace rage
{
	enum class fwModelType : std::uint8_t
	{
		Vehicle = 5,
		Ped = 6
	};

	struct fwModelId
	{
		static constexpr std::uint32_t Invalid = 0x3FFFFFu;
		std::uint32_t m_Value{ Invalid };

		constexpr std::uint32_t Index() const noexcept { return m_Value & Invalid; }
		constexpr bool IsValid() const noexcept { return Index() != Invalid; }
	};
	static_assert(sizeof(fwModelId) == 0x04);

	struct fwArchetypeHashBucket
	{
		std::uint32_t m_Pad0000;        // 0x0000
		std::uint32_t m_EntryCount;     // 0x0004
		const std::uint64_t* m_Keys;    // 0x0008 (mm3_lo64 model keys)
		std::uint64_t m_Pad0010;        // 0x0010
		const std::uint32_t* m_ModelIds;// 0x0018 (fwModelId values)
		std::uint32_t m_Pad0020;        // 0x0020
		std::uint32_t m_SubCount;       // 0x0024
		const std::uint32_t* m_SubIds;  // 0x0028
		char m_Pad0030[0x28];           // 0x0030
	};
	static_assert(sizeof(fwArchetypeHashBucket) == 0x58);

	struct fwArchetypeHashTable
	{
		std::uint32_t m_Pad0000;               // 0x0000
		std::uint32_t m_BucketCount;           // 0x0004
		fwArchetypeHashBucket m_Buckets[1];    // 0x0008 (array of m_BucketCount buckets)
	};
}
