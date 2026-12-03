#pragma once

#include <cstddef>
#include <cstdint>

namespace rage
{
	class strStreamingEngine
	{
	public:
		struct VTable
		{
			void* m_Slots00[0x13]; // 0x0000..0x0090
			void* (*Request)(strStreamingEngine* self, std::uint32_t strIndex, std::uint32_t flags); // +0x0098
			void* m_SlotA0;                                                                          // +0x00A0
			void (*SetNoLongerNeeded)(strStreamingEngine* self, std::uint32_t strIndex);             // +0x00A8
		};
		static_assert(offsetof(VTable, Request) == 0x98);
		static_assert(offsetof(VTable, SetNoLongerNeeded) == 0xA8);

		VTable* m_VTable; // 0x0000

		static constexpr std::uint32_t kFnGetStreamingEngineRva = 0x00A54D90u; // 0x140A54D90
		static constexpr std::uint32_t kFnResolveExtensionRva = 0x04EBBC30u;   // 0x144EBBC30
	};
	static_assert(offsetof(strStreamingEngine, m_VTable) == 0x00);

	class strStreamingRequest
	{
	public:
		void* m_VTable; // 0x0000 (0x146309860)

		static constexpr std::uint32_t kVTableRva = 0x06309860u;
	};

	namespace strStreamingExtensions
	{
		inline constexpr std::uint32_t kPrimaryTableRva = 0x062FCD30u;
		inline constexpr std::uint32_t kExtendedTableRva = 0x0618D9E0u;
		inline constexpr std::uint32_t kPrimaryModuleCount = 19u;
		inline constexpr std::uint32_t kExtendedModuleCount = 52u;

		inline constexpr const char* kPrimaryModules[kPrimaryModuleCount] = {
			"rpf", "zmf", "zdr", "zft", "zdd", "ztd", "zbn", "zbd", "zpd", "zbs",
			"zsd", "zmt", "zsc", "zcs", "zdatb", "zbdr", "zbdd", "zbft", "zvert"
		};

		inline constexpr const char* kExtendedModules[kExtendedModuleCount] = {
			"mrf", "cut", "gfx", "zcd", "zld", "zpmd", "zpm", "zed", "zpt", "zmap",
			"ztyp", "zch", "zldb", "zjd", "zad", "znv", "znvs", "zpl", "znd", "zvr",
			"zwr", "znh", "zfd", "zas", "zsm", "zscript", "zascript", "zsma", "iasf",
			"zfc", "zlfc", "zcg", "zasd", "rdb", "zfbs", "zcps", "zsp", "ztsl",
			"zmmd", "zfid", "zmsk", "zhdat", "znmd", "zsmm", "zascd", "zrd", "zsmam",
			"zldbmt", "znmd", "zkit", "zcgc", "zcov"
		};
	}
}
