#pragma once

#include "grcImage.hpp"
#include <cstddef>
#include <cstdint>

namespace rage
{
	class grcTexture;

	class grcGpuTextureResource
	{
	public:
		void* m_VTable;             // 0x0000 (0x1461ECDA0 when inline)
		grcTexture* m_OwnerTexture; // 0x0008 (back-pointer to owning grcTexture)
		std::uint8_t m_DimState;    // 0x0010 (0x10..0xB0)
		std::uint8_t m_Field11;     // 0x0011
		std::int8_t m_Indices[6];   // 0x0012..0x0017 (initialized to -1)
		void* m_Reserved0018;       // 0x0018

		static constexpr std::uint32_t kInlineVTableRva = 0x061ECDA0u;
	};
	static_assert(sizeof(grcGpuTextureResource) == 0x20);
	static_assert(offsetof(grcGpuTextureResource, m_VTable) == 0x00);
	static_assert(offsetof(grcGpuTextureResource, m_OwnerTexture) == 0x08);
	static_assert(offsetof(grcGpuTextureResource, m_DimState) == 0x10);
	static_assert(offsetof(grcGpuTextureResource, m_Indices) == 0x12);

	struct grcTextureTrackingNode
	{
		void* m_PrevOrHead; // 0x0000
		void* m_NextOrData; // 0x0008
	};
	static_assert(sizeof(grcTextureTrackingNode) == 0x10);

	class grcTexture
	{
	public:
		void* m_VTable;                          // 0x0000 (0x1461ECDB0)
		std::uint32_t m_RefCountOrFlags;         // 0x0008
		std::uint32_t m_Pad000C;                 // 0x000C
		std::uint16_t m_FactorySlot;             // 0x0010
		std::uint16_t m_GlobalTag;               // 0x0012
		std::uint32_t m_Pad0014;                 // 0x0014
		void* m_NameOrMetadata;                  // 0x0018
		void* m_AuxResourceData;                 // 0x0020
		grcGpuTextureResource* m_GpuResource;    // 0x0028 (points to +0x50 when inline)
		grcTextureTrackingNode* m_TrackingNode;  // 0x0030
		grcImageDesc m_Desc;                     // 0x0038..0x0045 (Width/Height/Depth/Dim/Fmt/Mips/Flags)
		std::uint16_t m_Field0046;               // 0x0046
		std::uint32_t m_RuntimeFlags0048;        // 0x0048
		std::uint32_t m_Pad004C;                 // 0x004C

		static constexpr std::uint32_t kVTableRva = 0x061ECDB0u;
		static constexpr std::uint32_t kGlobalTagRva = 0x0A943AB8u;
		static constexpr std::uint32_t kFnAllocRva = 0x0501F390u;
		static constexpr std::uint32_t kFnSizeSelectRva = 0x0501F470u;

		[[nodiscard]] std::uint16_t GetWidth() const noexcept { return m_Desc.m_Width; }
		[[nodiscard]] std::uint16_t GetHeight() const noexcept { return m_Desc.m_Height; }
		[[nodiscard]] std::uint16_t GetDepth() const noexcept { return m_Desc.m_DepthOrArraySize; }
		[[nodiscard]] std::uint8_t GetMipCount() const noexcept { return m_Desc.m_MipCount; }
		[[nodiscard]] std::uint8_t GetFormat() const noexcept { return m_Desc.m_Format; }
	};
	static_assert(sizeof(grcTexture) == 0x50);
	static_assert(offsetof(grcTexture, m_VTable) == 0x00);
	static_assert(offsetof(grcTexture, m_FactorySlot) == 0x10);
	static_assert(offsetof(grcTexture, m_GlobalTag) == 0x12);
	static_assert(offsetof(grcTexture, m_NameOrMetadata) == 0x18);
	static_assert(offsetof(grcTexture, m_AuxResourceData) == 0x20);
	static_assert(offsetof(grcTexture, m_GpuResource) == 0x28);
	static_assert(offsetof(grcTexture, m_TrackingNode) == 0x30);
	static_assert(offsetof(grcTexture, m_Desc) == 0x38);
	static_assert(offsetof(grcTexture, m_Field0046) == 0x46);
	static_assert(offsetof(grcTexture, m_RuntimeFlags0048) == 0x48);

	class grcTextureInline : public grcTexture
	{
	public:
		grcGpuTextureResource m_InlineGpuResource; // 0x0050..0x006F
	};
	static_assert(sizeof(grcTextureInline) == 0x70);
	static_assert(offsetof(grcTextureInline, m_InlineGpuResource) == 0x50);

	class grcTextureBuffer70
	{
	public:
		void* m_VTable;             // 0x0000 (0x1461ECE20)
		char m_Pad0008[0x40];       // 0x0008
		void* m_D3DResource0;       // 0x0048
		void* m_D3DResource1;       // 0x0050
		void* m_CpuMappingOrDesc;   // 0x0058
		void* m_DescriptorAlloc;    // 0x0060 (bitmask allocator)
		void* m_Reserved0068;       // 0x0068

		static constexpr std::uint32_t kVTableRva = 0x061ECE20u;
		static constexpr std::uint32_t kBaseVTableRva = 0x061E0340u;
		static constexpr std::uint32_t kFnAllocRva = 0x05CABD50u;
		static constexpr std::uint32_t kFnBaseCtorRva = 0x0501F480u;
		static constexpr std::uint32_t kFnInitRva = 0x019F48E0u;
		static constexpr std::uint32_t kFnCreateGpuRva = 0x02481AA0u;
	};
	static_assert(sizeof(grcTextureBuffer70) == 0x70);
	static_assert(offsetof(grcTextureBuffer70, m_VTable) == 0x00);
	static_assert(offsetof(grcTextureBuffer70, m_D3DResource0) == 0x48);
	static_assert(offsetof(grcTextureBuffer70, m_D3DResource1) == 0x50);
	static_assert(offsetof(grcTextureBuffer70, m_CpuMappingOrDesc) == 0x58);
	static_assert(offsetof(grcTextureBuffer70, m_DescriptorAlloc) == 0x60);

	namespace grcTextureFunctions
	{
		inline constexpr std::uint32_t kRegisterSlotRva = 0x00320090u;      // TexFactoryReg_140320090
		inline constexpr std::uint32_t kCreateFromImageRva = 0x0034BEB0u;   // CreateTexFromImage
		inline constexpr std::uint32_t kCreateFromImageTrampolineRva = 0x05204E60u;
		inline constexpr std::uint32_t kCreateFromDdsRva = 0x019F4A10u;     // CreateTexFromDDS
		inline constexpr std::uint32_t kCreateFromPngRva = 0x02498770u;     // TexturePngLoader
		inline constexpr std::uint32_t kCreateFromPngImplRva = 0x024987E0u;
		inline constexpr std::uint32_t kTexCreateGpuRva = 0x0193DE10u;      // TexCreateGpu
		inline constexpr std::uint32_t kTexBindSetupRva = 0x054DBDA0u;      // TexBindSetup
		inline constexpr std::uint32_t kTexResUploadRva = 0x0501F530u;      // TexResUpload
		inline constexpr std::uint32_t kDownloadedTextureDispatchRva = 0x0274C2A0u;
		inline constexpr std::uint32_t kExportDdsRva = 0x0249B800u;
		inline constexpr std::uint32_t kExportJpegRva = 0x0249BD10u;
		inline constexpr std::uint32_t kExportPngRva = 0x0249C4A0u;
		inline constexpr std::uint32_t kFastMipGenRva = 0x00CC0200u;        // FastMip%dOutputTexture%s
		inline constexpr std::uint32_t kFastMipShaderPtrRva = 0x07665C90u;  // *0x147665C90
	}
}
