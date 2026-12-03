#pragma once

#include <cstddef>
#include <cstdint>

class CTunableNode
{
public:
	std::uint32_t m_KeyHash;           // 0x0000
	char m_Pad0004[0x0014];            // 0x0004
	std::uint64_t m_Value;             // 0x0018 (int32/uint8/float bits; invalid sentinel 0x7FFFFFFF)
	char m_Pad0020[0x000C];            // 0x0020
	std::uint32_t m_ValueType;         // 0x002C (1 = float, 2 = bool)
	CTunableNode* m_Next;              // 0x0030
};
static_assert(offsetof(CTunableNode, m_KeyHash) == 0x00);
static_assert(offsetof(CTunableNode, m_Value) == 0x18);
static_assert(offsetof(CTunableNode, m_ValueType) == 0x2C);
static_assert(offsetof(CTunableNode, m_Next) == 0x30);

class CTunableHashMap
{
public:
	char m_Pad0000[0x0028];            // 0x0000
	CTunableNode** m_Buckets;          // 0x0028
	std::uint32_t m_BucketCount;       // 0x0030
	std::uint32_t m_Pad0034;           // 0x0034

	const CTunableNode* FindNode(std::uint32_t keyHash, std::uint32_t expectedType) const noexcept
	{
		if (!m_Buckets || m_BucketCount == 0u)
			return nullptr;
		const auto* node = m_Buckets[keyHash % m_BucketCount];
		while (node)
		{
			if (node->m_KeyHash == keyHash)
			{
				if (node->m_Value == 0x7FFFFFFFull || node->m_ValueType != expectedType)
					return nullptr;
				return node;
			}
			node = node->m_Next;
		}
		return nullptr;
	}

	bool TryGetBool(std::uint32_t keyHash, bool& inOutVal) const noexcept
	{
		if (const auto* node = FindNode(keyHash, 2u))
		{
			inOutVal = (static_cast<std::uint8_t>(node->m_Value) != 0u);
			return true;
		}
		return false;
	}
};
static_assert(offsetof(CTunableHashMap, m_Buckets) == 0x28);
static_assert(offsetof(CTunableHashMap, m_BucketCount) == 0x30);

class CTunables
{
public:
	static constexpr std::uintptr_t kTunablesPtrRva = 0x098FA218u;     // CTunables*
	static constexpr std::uintptr_t kLockStateRva = 0x098FA128u;       // RW spinlock
	static constexpr std::uintptr_t kLockGateRva = 0x098FA130u;

	char m_Pad0000[0x0090];            // 0x0000
	CTunableHashMap m_Map;             // 0x0090
};
static_assert(offsetof(CTunables, m_Map) == 0x90);

class CTunableContext
{
public:
	static constexpr std::uintptr_t kTunableContextPtrRva = 0x0AAE3B70u;

	char m_Pad0000[0x0040];            // 0x0000
	std::uint32_t m_ContentHash;       // 0x0040 (combined key = m_ContentHash + varHash)
};
static_assert(offsetof(CTunableContext, m_ContentHash) == 0x40);
