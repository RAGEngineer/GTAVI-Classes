#pragma once

#include <cstdint>

namespace rage
{
	class scrThread
	{
	public:
		enum class State : std::uint8_t
		{
			Killed = 7
		};

		bool IsActive() noexcept
		{
			auto* const* vtbl = *reinterpret_cast<void* const* const*>(this);
			if (!vtbl || !vtbl[0x58 / sizeof(void*)])
				return false;

			using IsActiveFn = bool(*)(void*);
			return reinterpret_cast<IsActiveFn>(vtbl[0x58 / sizeof(void*)])(this);
		}

		State GetState() const noexcept
		{
			return *reinterpret_cast<const State*>(reinterpret_cast<const std::uint8_t*>(this) + 0x344);
		}

		std::uint32_t GetThreadId() const noexcept
		{
			return *reinterpret_cast<const std::uint32_t*>(reinterpret_cast<const std::uint8_t*>(this) + 0x348);
		}

		std::uint32_t GetScriptHash() const noexcept
		{
			return *reinterpret_cast<const std::uint32_t*>(reinterpret_cast<const std::uint8_t*>(this) + 0x2B8);
		}

		void* GetStreamingEngine() const noexcept
		{
			return *reinterpret_cast<void* const*>(reinterpret_cast<const std::uint8_t*>(this) + 0x378);
		}

		static constexpr std::uint32_t kOffsetHashCapacity = 0x248u;
		static constexpr std::uint32_t kOffsetHashEntries = 0x250u;
		static constexpr std::uint32_t kOffsetScriptHash = 0x2B8u;
		static constexpr std::uint32_t kOffsetState = 0x344u;
		static constexpr std::uint32_t kOffsetThreadId = 0x348u;
		static constexpr std::uint32_t kOffsetStreamingEngine = 0x378u;
		static constexpr std::uint32_t kTlsHolderOffset = 0x1478u;
	};

	struct ScrThreadHashEntry
	{
		std::uint32_t m_ThreadId;   // 0x0000
		std::uint32_t m_Pad0004;    // 0x0004
		scrThread* m_ThreadPtr;     // 0x0008
	};
	static_assert(sizeof(ScrThreadHashEntry) == 0x10);

	struct ScrThreadHolder
	{
		void* m_Reserved;           // 0x0000
		scrThread* m_ActiveThread;  // 0x0008
	};
	static_assert(sizeof(ScrThreadHolder) == 0x10);

	namespace ScrThreadGlobals
	{
		inline constexpr std::uint32_t kThreadMapBaseRva = 0x098C1840u;          // 0x1498C1840
		inline constexpr std::uint32_t kThreadMapEntriesRva = 0x098C1848u;       // 0x1498C1848
		inline constexpr std::uint32_t kThreadMapCountRva = 0x098C1878u;         // 0x1498C1878
		inline constexpr std::uint32_t kWriteBarrier0Rva = 0x0ABCE178u;          // 0x14ABCE178
		inline constexpr std::uint32_t kWriteBarrier1Rva = 0x0ABCE1E8u;          // 0x14ABCE1E8
		inline constexpr std::uint32_t kWriteBarrier2Rva = 0x0ABCE1F8u;          // 0x14ABCE1F8
		inline constexpr std::uint32_t kFnGetHashOfThisScriptNameRva = 0x0445E0B0u;
		inline constexpr std::uint32_t kFnGetHashNameImplRva = 0x020F36C0u;
	}
}
