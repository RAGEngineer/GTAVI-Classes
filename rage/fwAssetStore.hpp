#pragma once

#include "atString.hpp"
#include <cstddef>
#include <cstdint>

namespace rage
{
	class fwAssetStore
	{
	public:
		void* m_VTable;                // 0x0000
		std::uint32_t m_Field0008;     // 0x0008
		std::uint32_t m_Field000C;     // 0x000C
		std::uint32_t m_Field0010;     // 0x0010
		std::uint32_t m_Pad0014;       // 0x0014
		atString m_StoreName;          // 0x0018..0x0027
		std::uint8_t m_Field0028;      // 0x0028
		std::uint8_t m_Pad0029[3];     // 0x0029
		std::uint32_t m_StreamModuleId;// 0x002C
		std::uint32_t m_Field0030;     // 0x0030
		std::uint8_t m_Field0034;      // 0x0034
		char m_Pad0035[0x23];          // 0x0035
		void* m_Field0058;             // 0x0058
		char m_Pad0060[0x10];          // 0x0060
		atString m_Extension;          // 0x0070..0x007F
		std::uint32_t m_LockState0080; // 0x0080
		std::uint32_t m_EntryCount;    // 0x0084
		void* m_Entries;               // 0x0088
		char m_Pad0090[0x18];          // 0x0090
		std::uint8_t m_Initialized;    // 0x00A8

		static constexpr std::uint32_t kBaseVTableRva = 0x0658FE50u;
		static constexpr std::uint32_t kRscStoreVTableRva = 0x061D0050u;

		static constexpr std::uint32_t kFnIsValidRva = 0x01BBA6E0u;
		static constexpr std::uint32_t kFnGetStatusRva = 0x04D9EDB0u;
		static constexpr std::uint32_t kFnIsLoadedRva = 0x04DA2360u;

		static constexpr std::uint32_t kFnTxdDoesExistRva = 0x044F7040u;
		static constexpr std::uint32_t kFnTxdRequestRva = 0x05B97940u;
		static constexpr std::uint32_t kFnTxdHasLoadedRva = 0x044F4960u;
		static constexpr std::uint32_t kFnTxdSetNoLongerNeededRva = 0x044F34E0u;
		static constexpr std::uint32_t kFnGraphicsReqTxdRva = 0x03C29170u;

		static constexpr std::uint32_t PackStrIndex(std::uint32_t moduleType, std::uint32_t slot) noexcept
		{
			return (moduleType << 22) | (slot & 0x3FFFFFu);
		}
	};
	static_assert(offsetof(fwAssetStore, m_VTable) == 0x00);
	static_assert(offsetof(fwAssetStore, m_StoreName) == 0x18);
	static_assert(offsetof(fwAssetStore, m_Field0058) == 0x58);
	static_assert(offsetof(fwAssetStore, m_Extension) == 0x70);
	static_assert(offsetof(fwAssetStore, m_EntryCount) == 0x84);
	static_assert(offsetof(fwAssetStore, m_Entries) == 0x88);
	static_assert(offsetof(fwAssetStore, m_Initialized) == 0xA8);

	namespace AssetStores
	{
		inline constexpr std::uint32_t kSecMotionStoreRva             = 0x09251178u; // vt 0x1461D0050
		inline constexpr std::uint32_t kDrawableStoreRva              = 0x0A92E7D0u; // vt 0x1461D0050
		inline constexpr std::uint32_t kDwdStoreRva                   = 0x0A92E700u; // vt 0x1461D0050
		inline constexpr std::uint32_t kTxdStoreRva                   = 0x0AB42E88u; // vt 0x1461D0050
		inline constexpr std::uint32_t kFragmentStoreRva              = 0x0A92E8A0u; // vt 0x1461D0050
		inline constexpr std::uint32_t kStaticBoundsStoreRva          = 0x0AAD3DA0u; // vt 0x1461D0050
		inline constexpr std::uint32_t kAnimSceneDictStoreRva         = 0x08002B98u; // vt 0x14633C6F0
		inline constexpr std::uint32_t kStreamVertexStoreRva          = 0x098D5718u; // vt 0x1461D1E20
		inline constexpr std::uint32_t kMotionMatcherStoreRva         = 0x093F3668u; // vt 0x1461D14B0
		inline constexpr std::uint32_t kMotionStoreRva                = 0x0A955178u; // vt 0x1461D1260
		inline constexpr std::uint32_t kComputeGraphStoreRva          = 0x07BDE288u; // vt 0x14633CA30
		inline constexpr std::uint32_t kComputeGraphConstantsStoreRva = 0x07BDE338u; // vt 0x14633CA30
		inline constexpr std::uint32_t kPoseMatcherStoreRva           = 0x080046D8u; // vt 0x1461D1800
		inline constexpr std::uint32_t kBvhDwdStoreRva                = 0x076D5BE8u; // vt 0x1461D1C00
		inline constexpr std::uint32_t kFacialTangentSpaceLutStoreRva = 0x07BDEF58u; // vt 0x14633CD50
		inline constexpr std::uint32_t kBvhDrawableStoreRva           = 0x084208C0u; // vt 0x1461D1AF0
		inline constexpr std::uint32_t kBvhFragmentStoreRva           = 0x08420980u; // vt 0x1461D1D10
		inline constexpr std::uint32_t kFacialIdentityStoreRva        = 0x0875A080u; // vt 0x146208020
		inline constexpr std::uint32_t kSecMotionAssetMapStoreRva     = 0x092510C8u; // vt 0x14633CF00
		inline constexpr std::uint32_t kClipStoreRva                  = 0x0AB3CDF8u; // vt 0x1461CFE30
		inline constexpr std::uint32_t kAnimStoreRva                  = 0x08004810u; // vt 0x1461CFF40
		inline constexpr std::uint32_t kMapTypesStoreRva              = 0x07C21AC8u; // vt 0x1461D0ED0
		inline constexpr std::uint32_t kImageMaskStoreRva             = 0x076B9178u; // vt 0x1461D04B0
		inline constexpr std::uint32_t kNetworkDefStoreRva            = 0x0A02DD78u; // vt 0x1461D16E0
		inline constexpr std::uint32_t kHeightMapStoreRva             = 0x08002788u; // vt 0x146208020
		inline constexpr std::uint32_t kMapDataStoreRva               = 0x0A024230u; // vt 0x1461D07F0
		inline constexpr std::uint32_t kPtFxAssetStoreRva             = 0x07BBA998u; // vt 0x146307650
		inline constexpr std::uint32_t kScaleformStoreRva             = 0x0AB42F70u; // vt 0x14658FD40
		inline constexpr std::uint32_t kFwdbStoreRva                  = 0x098CBAA8u; // vt 0x14655A830
		inline constexpr std::uint32_t kFrameFilterStoreRva           = 0x0ABBDF18u; // vt 0x1461D0270
		inline constexpr std::uint32_t kJointLimitDictStoreRva        = 0x0800A038u; // vt 0x1461D06D0
		inline constexpr std::uint32_t kRigStoreRva                   = 0x07BDF9F0u; // vt 0x1461D1910
		inline constexpr std::uint32_t kScriptStoreRva                = 0x09DD7BC8u; // vt 0x14630AAE0
		inline constexpr std::uint32_t kAnimScriptDataStoreRva        = 0x07BDD5E8u; // vt 0x1461D1800
		inline constexpr std::uint32_t kComputeSchemeStoreRva         = 0x07BDE3E8u; // vt 0x14633CB50
	}
}
