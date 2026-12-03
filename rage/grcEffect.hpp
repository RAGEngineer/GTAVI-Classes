#pragma once

#include <cstddef>
#include <cstdint>

namespace rage
{
	struct grcEffectPass
	{
		std::uint8_t m_Pad0000[0x18]; // 0x0000..0x0017
	};
	static_assert(sizeof(grcEffectPass) == 0x18);

	struct grcEffectPassProgram
	{
		char m_Pad0000[0x30];          // 0x0000
		void* m_VertexShader;          // 0x0030
		void* m_PixelShader;           // 0x0038
		void* m_GeometryOrComputeShader; // 0x0040
		char m_Pad0048[0x08];          // 0x0048
		std::uint8_t m_StageTag0;      // 0x0050
		std::uint8_t m_StageTag1;      // 0x0051
		std::uint8_t m_StageTag2;      // 0x0052
		std::uint8_t m_Pad0053[5];     // 0x0053
	};
	static_assert(offsetof(grcEffectPassProgram, m_VertexShader) == 0x30);
	static_assert(offsetof(grcEffectPassProgram, m_PixelShader) == 0x38);
	static_assert(offsetof(grcEffectPassProgram, m_GeometryOrComputeShader) == 0x40);
	static_assert(offsetof(grcEffectPassProgram, m_StageTag0) == 0x50);
	static_assert(offsetof(grcEffectPassProgram, m_StageTag1) == 0x51);
	static_assert(offsetof(grcEffectPassProgram, m_StageTag2) == 0x52);

	class grcEffect
	{
	public:
		void* m_VTable;                         // 0x0000
		std::uint32_t m_Flags;                  // 0x0008
		char m_Pad000C[0xC5C];                  // 0x000C
		std::uint32_t* m_TechniqueDescriptors;  // 0x0C68 (bextr 0x90F decoded per pass)
		grcEffectPass* m_Passes;                // 0x0C70 (stride 0x18)
		grcEffectPassProgram** m_PassPrograms;  // 0x0C78

		static constexpr std::uint32_t kFnBindPassRva = 0x054793F0u; // 0x1454793F0
	};
	static_assert(offsetof(grcEffect, m_Flags) == 0x08);
	static_assert(offsetof(grcEffect, m_TechniqueDescriptors) == 0xC68);
	static_assert(offsetof(grcEffect, m_Passes) == 0xC70);
	static_assert(offsetof(grcEffect, m_PassPrograms) == 0xC78);
}
