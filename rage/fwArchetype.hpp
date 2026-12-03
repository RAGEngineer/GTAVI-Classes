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

	class alignas(16) fwArchetype
	{
	public:
		void* m_VTable;                    // 0x0000 (0x146208150, 45+ slots)
		void* m_DynamicEntityPtr;          // 0x0008
		char m_ExtensionList[0x20];        // 0x0010 (fwExtensionList)
		float m_BoundingMin[3];            // 0x0030
		float m_LodDist;                   // 0x003C
		float m_BoundingMax[3];            // 0x0040
		float m_Field004C;                 // 0x004C
		std::uint16_t m_Flags50;           // 0x0050
		std::uint8_t m_Flags52;            // 0x0052 (bit 1 = object/dynamicCover)
		std::uint8_t m_Pad0053[5];         // 0x0053
		std::uint32_t m_AssetIndex;        // 0x0058 (0x3FFFFF invalid)
		fwModelId m_ModelId;               // 0x005C
		std::uint64_t m_HashKey;           // 0x0060 (mm3_lo64 model key)
		std::uint32_t m_NameHash;          // 0x0068 (joaat model name)
		std::uint32_t m_Pad006C;           // 0x006C
		void* m_AssetPtr;                  // 0x0070
		std::uint64_t m_Field0078;         // 0x0078 (0x3FFFFF default)
		std::uint16_t m_Field0080;         // 0x0080 (0xFFF0 default)
		std::uint16_t m_Field0082;         // 0x0082 (0xFFFF default)
		std::uint8_t m_AssetTypeBits;      // 0x0084 (& 7 = asset type, bit 5 = flag)
		char m_Pad0085[0x0B];              // 0x0085
	};
	static_assert(sizeof(fwArchetype) == 0x90);
}
