#pragma once

#include <cstddef>
#include <cstdint>

namespace rage
{
	class grcImage;
	class grcTexture;

	class grcTextureFactory
	{
	public:
		struct VTable
		{
			void* m_Slots00[0x0C]; // 0x0000..0x0058
			void* (*PushRenderTarget)(grcTextureFactory* self, void* target, void* depth); // +0x0060 (0x14515ABB0)
		};
		static_assert(offsetof(VTable, PushRenderTarget) == 0x60);

		VTable* m_VTable; // 0x0000

		static constexpr std::uint32_t kInstancePtrRva = 0x0ABCC310u;       // *0x14ABCC310
		static constexpr std::uint32_t kD3D12DevicePtrRva = 0x08759D00u;    // *0x148759D00
		static constexpr std::uint32_t kCmdAdapterPtrRva = 0x07665CB8u;     // *0x147665CB8
		static constexpr std::uint32_t kAdapterTable0Rva = 0x075E7EC0u;     // 0x1475E7EC0
		static constexpr std::uint32_t kAdapterTable1Rva = 0x075E7F20u;     // 0x1475E7F20
		static constexpr std::uint32_t kAdapterVTable0Rva = 0x061ECFC0u;    // 0x1461ECFC0 (64 slots)
		static constexpr std::uint32_t kAdapterVTable1Rva = 0x061ED2C0u;    // 0x1461ED2C0 (64 slots)
		static constexpr std::uint32_t kFnAdapterCtorRva = 0x04E6B090u;     // 0x144E6B090
		static constexpr std::uint32_t kFnCmdAdapterInitRva = 0x04E6B140u;  // 0x144E6B140
		static constexpr std::uint32_t kFnPushRenderTargetRva = 0x0515ABB0u;// 0x14515ABB0
	};
	static_assert(offsetof(grcTextureFactory, m_VTable) == 0x00);

	struct grcCmdListAdapterEntry
	{
		void** m_VTable; // 0x0000 (0x1461ECFC0 or 0x1461ED2C0)
		void* m_Context; // 0x0008
	};
	static_assert(sizeof(grcCmdListAdapterEntry) == 0x10);
	static_assert(offsetof(grcCmdListAdapterEntry, m_VTable) == 0x00);
	static_assert(offsetof(grcCmdListAdapterEntry, m_Context) == 0x08);
}
