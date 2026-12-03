#pragma once

#include <cstddef>
#include <cstdint>

namespace rage
{
	struct sysDataStreamNode
	{
		static constexpr std::uint32_t kMagicSdsm = 0x6D736473u; // "sdsm"

		std::uint64_t m_Magic;              // 0x0000 ("sdsm")
		std::uint32_t m_Flags;              // 0x0008
		std::uint32_t m_StreamMode;         // 0x000C
		void* m_Owner;                      // 0x0010
		void* m_Reserved0018;               // 0x0018
		void* m_AuxBufferBegin;             // 0x0020 (optional allocation)
		void* m_AuxBufferCur;               // 0x0028
		std::uint64_t m_CallbackCtx;        // 0x0030
		std::uint32_t* m_RingWritePtr;      // 0x0038
		std::uint32_t* m_RingReadPtr;       // 0x0040
		std::uint32_t* m_RingEndPtr;        // 0x0048
		void* m_Reserved0050;               // 0x0050
		std::uint32_t m_State0058;          // 0x0058
		std::uint32_t m_Pad005C;            // 0x005C
		std::uint64_t m_Pad0060;            // 0x0060
		std::uint32_t m_Capacity;           // 0x0068
		std::uint32_t m_PendingCount;       // 0x006C
		void* m_BackingMemory;              // 0x0070 (4-byte-aligned alloc)
		std::uint64_t m_Pad0078;            // 0x0078
	};
	static_assert(sizeof(sysDataStreamNode) == 0x80);
	static_assert(offsetof(sysDataStreamNode, m_Magic) == 0x00);
	static_assert(offsetof(sysDataStreamNode, m_Owner) == 0x10);
	static_assert(offsetof(sysDataStreamNode, m_CallbackCtx) == 0x30);
	static_assert(offsetof(sysDataStreamNode, m_RingWritePtr) == 0x38);
	static_assert(offsetof(sysDataStreamNode, m_RingReadPtr) == 0x40);
	static_assert(offsetof(sysDataStreamNode, m_RingEndPtr) == 0x48);
	static_assert(offsetof(sysDataStreamNode, m_Capacity) == 0x68);
	static_assert(offsetof(sysDataStreamNode, m_PendingCount) == 0x6C);
	static_assert(offsetof(sysDataStreamNode, m_BackingMemory) == 0x70);

	namespace fiDirectStorageGlobals
	{
		inline constexpr std::uint32_t kManagerPtrRva = 0x078F5E78u;          // *0x1478F5E78
		inline constexpr std::uint32_t kStreamGuid0Rva = 0x062FC7E8u;         // 128-bit GUID at 0x1462FC7E8
		inline constexpr std::uint32_t kStreamGuid1Rva = 0x062FC7F8u;         // 128-bit GUID at 0x1462FC7F8
		inline constexpr std::uint32_t kFnCreateStreamNodeRva = 0x028C9460u;   // 0x1428C9460
		inline constexpr std::uint32_t kFnDestroyStreamNodeRva = 0x028C9480u;  // 0x1428C9480
	}
}
