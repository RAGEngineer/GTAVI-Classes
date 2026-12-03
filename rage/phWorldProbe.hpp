#pragma once

#include <cstdint>

namespace rage
{
	namespace phWorldProbe
	{
		inline constexpr std::uint32_t kPhysicsWorldPtrRva             = 0x0AB440C8u; // *0x14AB440C8
		inline constexpr std::uint32_t kFnPhysicsActivateRva           = 0x044FBB70u; // 0x1444FBB70
		inline constexpr std::uint32_t kFnPhysicsActivateImplRva       = 0x05E54090u; // 0x145E54090
		inline constexpr std::uint32_t kFnPhysicsWorldDispatchRva      = 0x015A7A10u; // 0x1415A7A10
		inline constexpr std::uint32_t kFnShapeTestStartLos0Rva        = 0x04462E00u; // 0x144462E00
		inline constexpr std::uint32_t kFnShapeTestStartLos1Rva        = 0x044631E0u; // 0x1444631E0
		inline constexpr std::uint32_t kFnShapeTestStartLosImplRva     = 0x0447E110u; // 0x14447E110
		inline constexpr std::uint32_t kFnShapeTestDescCtorRva         = 0x051AE520u; // 0x1451AE520
		inline constexpr std::uint32_t kFnShapeTestGetResultRva        = 0x0445F390u; // 0x14445F390
		inline constexpr std::uint32_t kFnShapeTestGetResultImplRva    = 0x01ABA1A0u; // 0x141ABA1A0
	}
}
