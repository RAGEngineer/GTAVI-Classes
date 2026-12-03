#pragma once

#include <cstddef>
#include <cstdint>

namespace rage
{
	namespace ScaleformGlobals
	{
		inline constexpr std::uint32_t kScaleformStoreRva = 0x0AB42F70u;           // 0x14AB42F70
		inline constexpr std::uint32_t kScaleformStoreVTableRva = 0x0658FD40u;     // 0x14658FD40
		inline constexpr std::uint32_t kFnHalPushRenderTargetRva = 0x0538FD00u;    // 0x14538FD00
		inline constexpr std::uint32_t kStrBeginSceneRva = 0x06782886u;            // 0x146782886
		inline constexpr std::uint32_t kStrBeginFrameRva = 0x067829D9u;            // 0x1467829D9
		inline constexpr std::uint32_t kStrBeginDisplayRva = 0x0677895Cu;          // 0x14677895C
	}
}
