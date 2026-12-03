#pragma once

#include <cstdint>

namespace rage
{
	struct scrTypeRecord
	{
		char m_Pad0000[0x10];          // 0x0000
		std::uint64_t m_TypeHash;      // 0x0010
		char m_Pad0018[0x70];          // 0x0018
	};
	static_assert(sizeof(scrTypeRecord) == 0x88);

	struct scrTypeModule
	{
		char m_Pad0000[0x30];          // 0x0000
		scrTypeRecord* m_TypeRecords;  // 0x0030
	};

	struct scrTypeRange
	{
		scrTypeModule* m_Module;       // 0x0000
		std::uint64_t m_Unknown0008;   // 0x0008
		std::uint32_t m_BaseToken;     // 0x0010
		std::uint32_t m_EndToken;      // 0x0014
	};
	static_assert(sizeof(scrTypeRange) == 0x18);

	class scrProgram
	{
	public:
		char m_Pad0000[0x6C];          // 0x0000
		std::uint32_t m_Flags;         // 0x006C
		std::uint32_t m_ArgStructSize; // 0x0070
		char m_Pad0074[0xD0];          // 0x0074
		std::uint32_t m_TypeRangeCount;// 0x0144
		scrTypeRange* m_TypeRanges;    // 0x0148

		static constexpr std::uint32_t kFnRegisterArgStructRva = 0x03DDF4F0u; // 0x143DDF4F0
	};
	static_assert(offsetof(scrProgram, m_Flags) == 0x6C);
	static_assert(offsetof(scrProgram, m_ArgStructSize) == 0x70);
	static_assert(offsetof(scrProgram, m_TypeRangeCount) == 0x144);
	static_assert(offsetof(scrProgram, m_TypeRanges) == 0x148);
}
