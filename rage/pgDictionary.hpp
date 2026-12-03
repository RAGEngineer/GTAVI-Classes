#pragma once

#include <cstddef>
#include <cstdint>

namespace rage
{
	template <typename T>
	struct pgDictionaryEntry
	{
		std::uint32_t m_Hash;    // 0x0000 (sorted joaat / lookup key)
		std::uint32_t m_Pad0004; // 0x0004
		T* m_Item;               // 0x0008
	};
	static_assert(sizeof(pgDictionaryEntry<void>) == 0x10);

	template <typename T>
	class pgDictionary
	{
	public:
		void* m_VTable;                 // 0x0000
		void* m_BlockMap;               // 0x0008 (pgBase::m_BlockMap)
		pgDictionary<T>* m_Parent;      // 0x0010
		std::uint32_t m_RefCount;       // 0x0018
		std::uint32_t m_Pad001C;        // 0x001C
		std::uint32_t* m_Hashes;        // 0x0020 (sorted array of m_Count hashes)
		std::uint16_t m_Count;          // 0x0028
		std::uint16_t m_Capacity;       // 0x002A
		std::uint32_t m_Pad002C;        // 0x002C
		T** m_Values;                   // 0x0030 (parallel array of T* pointers)

		static constexpr std::uint32_t kFallbackTxdPtrRva = 0x0AB83B08u; // *0x14AB83B08
		static constexpr std::uint32_t kFnIsTextureInDictRva = 0x03C2B640u;

		[[nodiscard]] T* LookupLocal(std::uint32_t hash) const noexcept
		{
			if (!m_Hashes || !m_Values || m_Count == 0)
				return nullptr;

			std::uint32_t lo = 0;
			std::uint32_t hi = m_Count;
			while (lo < hi)
			{
				const std::uint32_t mid = lo + ((hi - lo) >> 1);
				const std::uint32_t midHash = m_Hashes[mid];
				if (midHash == hash)
					return m_Values[mid];
				if (midHash < hash)
					lo = mid + 1;
				else
					hi = mid;
			}
			return nullptr;
		}

		[[nodiscard]] T* Lookup(std::uint32_t hash) const noexcept
		{
			for (const pgDictionary<T>* dict = this; dict; dict = dict->m_Parent)
			{
				if (T* found = dict->LookupLocal(hash))
					return found;
			}
			return nullptr;
		}
	};
	static_assert(sizeof(pgDictionary<void>) == 0x38);
	static_assert(offsetof(pgDictionary<void>, m_Parent) == 0x10);
	static_assert(offsetof(pgDictionary<void>, m_Hashes) == 0x20);
	static_assert(offsetof(pgDictionary<void>, m_Count) == 0x28);
	static_assert(offsetof(pgDictionary<void>, m_Values) == 0x30);
}
