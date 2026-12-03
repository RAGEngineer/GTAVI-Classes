#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace rage
{
	struct audSoundClassSizeEntry
	{
		const char* m_Name;      // 0x0000
		std::uint32_t m_Size;    // 0x0008
		std::uint32_t m_Pad000C; // 0x000C
	};
	static_assert(sizeof(audSoundClassSizeEntry) == 0x10);
	static_assert(offsetof(audSoundClassSizeEntry, m_Name) == 0x00);
	static_assert(offsetof(audSoundClassSizeEntry, m_Size) == 0x08);

	namespace audSoundRegistry
	{
		inline constexpr std::uint32_t kFnSizeTableLookupRva = 0x01E77C40u; // 0x141E77C40
		inline constexpr std::uint32_t kSoundHashMapRva = 0x0A9E8CA0u;      // 0x14A9E8CA0
		inline constexpr std::uint32_t kSoundRegistryAuxRva = 0x0A9E8CB0u;  // 0x14A9E8CB0
		inline constexpr std::uint32_t kClassCount = 49u;                   // 0x31

		struct ClassSizePair
		{
			std::string_view name;
			std::uint32_t size;
		};

		inline constexpr ClassSizePair kClassSizes[kClassCount] = {
			{ "audSound",                       0x100u }, // [ 0] 0x14678434B
			{ "audLoopingSound",                0x1D0u }, // [ 1] 0x14678425D
			{ "audEnvelopeSound",               0x230u }, // [ 2] 0x146784309
			{ "audTwinLoopSound",               0x1E8u }, // [ 3] 0x1467840B6
			{ "audSpeechSound",                 0x130u }, // [ 4] 0x146784235
			{ "audOnStopSound",                 0x1A0u }, // [ 5] 0x1467840A7
			{ "audWrapperSound",                0x258u }, // [ 6] 0x146784086
			{ "audSequentialSound",             0x1B0u }, // [ 7] 0x1467841A1
			{ "audStreamingSound",              0x1D0u }, // [ 8] 0x14678426D
			{ "audRetriggeredOverlappedSound",  0x208u }, // [ 9] 0x14678438B
			{ "audCrossfadeSound",              0x240u }, // [10] 0x146784339
			{ "audCollapsingStereoSound",       0x150u }, // [11] 0x1467840FD
			{ "audSimpleSound",                 0x138u }, // [12] 0x14678431A
			{ "audImpulseResponseSound",        0x1F0u }, // [13] 0x1467842D7
			{ "audMultitrackSound",             0x108u }, // [14] 0x1467841DA
			{ "audRandomizedSound",             0x1A0u }, // [15] 0x146784367
			{ "audRandomizedVariationSound",    0x1A0u }, // [16] 0x14678413F
			{ "audEnvironmentSound",            0x240u }, // [17] 0x146784038
			{ "audDynamicEntitySound",          0x1A0u }, // [18] 0x146784000
			{ "audSequentialOverlapSound",      0x210u }, // [19] 0x1467840C7
			{ "audModularSynthSound",           0x128u }, // [20] 0x1467841FE
			{ "audGranularSound",               0x218u }, // [21] 0x146784096
			{ "audDirectionalSound",            0x170u }, // [22] 0x14678418D
			{ "audKineticSound",                0x240u }, // [23] 0x1467843E2
			{ "audSwitchSound",                 0x1B8u }, // [24] 0x146784213
			{ "audVariableCurveSound",          0x148u }, // [25] 0x1467842A6
			{ "audVariablePrintValueSound",     0x138u }, // [26] 0x1467842BC
			{ "audVariableBlockSound",          0x1E8u }, // [27] 0x1467841C4
			{ "audIfSound",                     0x128u }, // [28] 0x14678429B
			{ "audMathOperationSound",          0x258u }, // [29] 0x146784116
			{ "audParameterTransformSound",     0x260u }, // [30] 0x14678415B
			{ "audFluctuatorSound",             0x208u }, // [31] 0x146784073
			{ "audAutomationSound",             0x1A0u }, // [32] 0x14678412C
			{ "audExternalStreamSound",         0x118u }, // [33] 0x146784176
			{ "audSpeechSelectorSound",         0x110u }, // [34] 0x14678405C
			{ "audInstanceLimitingSound",       0x1C0u }, // [35] 0x146784244
			{ "audMixerPatchSound",             0x1D0u }, // [36] 0x146784222
			{ "audContextSound",                0x1F0u }, // [37] 0x146784016
			{ "audCollapsingPannedSound",       0x120u }, // [38] 0x1467843C9
			{ "audCollapsingBFormatPannedSound",0x110u }, // [39] 0x1467843A9
			{ "audGraphicalEnvelopeSound",      0x1D0u }, // [40] 0x1467842EF
			{ "audOnLimitSound",                0x230u }, // [41] 0x14678404C
			{ "audGameEventSound",              0x110u }, // [42] 0x146784026
			{ "audNetworkSound",                0x108u }, // [43] 0x1467841B4
			{ "audSubmixedSound",               0x1E8u }, // [44] 0x14678437A
			{ "audContextParameterMapSound",    0x110u }, // [45] 0x1467840E1
			{ "audSoundFieldSound",             0x138u }, // [46] 0x146784354
			{ "audMidSideSound",                0x100u }, // [47] 0x146784329
			{ "audFallbackSound",               0x110u }, // [48] 0x1467841ED
		};

		[[nodiscard]] constexpr std::uint32_t FindSizeByName(std::string_view name) noexcept
		{
			for (const auto& entry : kClassSizes)
			{
				if (entry.name == name)
					return entry.size;
			}
			return 0u;
		}
	}

	static_assert(audSoundRegistry::FindSizeByName("audSound") == 0x100u);
	static_assert(audSoundRegistry::FindSizeByName("audSimpleSound") == 0x138u);
	static_assert(audSoundRegistry::FindSizeByName("audLoopingSound") == 0x1D0u);
	static_assert(audSoundRegistry::FindSizeByName("audEnvelopeSound") == 0x230u);
	static_assert(audSoundRegistry::FindSizeByName("audFallbackSound") == 0x110u);
}
