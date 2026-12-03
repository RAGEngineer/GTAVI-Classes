#pragma once

#include <cstddef>
#include <cstdint>

namespace rage
{
	namespace DrawableConstants
	{
		inline constexpr std::uint32_t kLodHigh   = 0u;
		inline constexpr std::uint32_t kLodMed    = 1u;
		inline constexpr std::uint32_t kLodLow    = 2u;
		inline constexpr std::uint32_t kLodVlow   = 3u;
		inline constexpr std::uint32_t kLodCount  = 4u;

		inline constexpr std::uint32_t kDrawableStoreRva      = 0x0A92E7D0u; // DrawableStore (.zdr)
		inline constexpr std::uint32_t kDwdStoreRva           = 0x0A92E700u; // DwdStore (.zdd)
		inline constexpr std::uint32_t kFragmentStoreRva      = 0x0A92E8A0u; // FragmentStore (.zft)
		inline constexpr std::uint32_t kFnPlaceDrawableRva    = 0x00591EA0u; // Row 3[2] .zdr placement
		inline constexpr std::uint32_t kFnPlaceFragmentRva    = 0x02758930u; // Row 3[3] .zft placement
		inline constexpr std::uint32_t kFnPlaceTxdRva         = 0x028C63C0u; // Row 3[5] .ztd placement
		inline constexpr std::uint32_t kFnPlaceBlendShapeRva  = 0x00BB7060u; // Row 3[9] .zbs placement
		inline constexpr std::uint32_t kFnPlaceMaterialRva    = 0x005909B0u; // Row 3[11] .zmt placement
		inline constexpr std::uint32_t kFnPlaceVertStreamRva  = 0x028C64F0u; // Row 3[18] .zvert placement
	}

	class rmcDrawableBase
	{
	public:
		void* m_VTable;   // 0x0000
		void* m_BlockMap; // 0x0008 (pgBase::m_BlockMap)
	};
	static_assert(offsetof(rmcDrawableBase, m_VTable) == 0x00);
	static_assert(offsetof(rmcDrawableBase, m_BlockMap) == 0x08);
}
