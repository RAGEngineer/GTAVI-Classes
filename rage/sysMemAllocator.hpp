#pragma once

#include <cstddef>
#include <cstdint>

namespace rage
{
	class sysMemAllocator
	{
	public:
		struct VTable
		{
			void* m_Slot00[0x19]; // 0x0000..0x00C0
			bool (*IsValidPointer)(sysMemAllocator* self, const void* ptr); // +0x00C8
		};
		static_assert(offsetof(VTable, IsValidPointer) == 0xC8);

		VTable* m_VTable; // 0x0000

		static constexpr std::uint32_t kTlsCurrentOffset = 0x13A8u;
		static constexpr std::uint32_t kMasterAllocatorPtrRva = 0x0AAD45B0u;
		static constexpr std::uint32_t kArena0PtrRva = 0x09E1DAC0u;
		static constexpr std::uint32_t kArena1PtrRva = 0x09E1DAC8u;
		static constexpr std::uint32_t kArena2PtrRva = 0x09E1DAD0u;

		static constexpr std::uint32_t kFnAllocRva = 0x04F97130u;
		static constexpr std::uint32_t kFnAllocImplRva = 0x04FAC3C0u;
		static constexpr std::uint32_t kFnAllocAlignedTaggedRva = 0x04D9C140u;
		static constexpr std::uint32_t kFnFreeRva = 0x04D9C130u;
		static constexpr std::uint32_t kFnFreeImpl0Rva = 0x00003AB0u;
		static constexpr std::uint32_t kFnFreeImpl1Rva = 0x00093420u;
	};
	static_assert(offsetof(sysMemAllocator, m_VTable) == 0x00);
}
