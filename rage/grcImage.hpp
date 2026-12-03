#pragma once

#include <cstddef>
#include <cstdint>

namespace rage
{
	enum class grcImageDimension : std::uint8_t
	{
		Tex1D = 0,
		Tex2D = 1,
		TexCube = 2, // <= 6 faces
		Tex3D = 3
	};

	enum class grcImageFormat : std::uint8_t
	{
		Unknown = 0x00,
		Fmt14   = 0x14,
		Fmt28   = 0x28,
		Fmt37   = 0x37,
		Fmt76   = 0x76
	};

#pragma pack(push, 1)
	struct grcImageDesc
	{
		std::uint16_t m_Width;            // 0x0000
		std::uint16_t m_Height;           // 0x0002
		std::uint16_t m_DepthOrArraySize; // 0x0004
		grcImageDimension m_DimensionType;// 0x0006 (0=1D, 1=2D, 2=Cube, 3=3D)
		std::uint8_t m_Format;            // 0x0007 (planar/compression bitmask 0x80010000100000ULL for <=0x37, or 0x76)
		std::uint8_t m_Field08;           // 0x0008
		std::uint8_t m_MipCount;          // 0x0009 ((mip - 1) < 0x0D)
		std::uint8_t m_Field0A;           // 0x000A
		std::uint8_t m_Flags0B;           // 0x000B (bit 0 = derived compression/layout flag)
		std::uint8_t m_Flags0C;           // 0x000C (bit 0 = derived flag, mirrors texture +0x44)
		std::uint8_t m_ValidationFlags;   // 0x000D (bit 1 = valid, bit 0 = invalid, mirrors texture +0x45)
	};
#pragma pack(pop)
	static_assert(sizeof(grcImageDesc) == 0x0E);
	static_assert(offsetof(grcImageDesc, m_Width) == 0x00);
	static_assert(offsetof(grcImageDesc, m_Height) == 0x02);
	static_assert(offsetof(grcImageDesc, m_DepthOrArraySize) == 0x04);
	static_assert(offsetof(grcImageDesc, m_DimensionType) == 0x06);
	static_assert(offsetof(grcImageDesc, m_Format) == 0x07);
	static_assert(offsetof(grcImageDesc, m_MipCount) == 0x09);
	static_assert(offsetof(grcImageDesc, m_Flags0C) == 0x0C);
	static_assert(offsetof(grcImageDesc, m_ValidationFlags) == 0x0D);

	namespace dds
	{
		inline constexpr std::uint32_t kMagicDds  = 0x20534444u; // "DDS "
		inline constexpr std::uint32_t kFourCcDxt1 = 0x31545844u; // "DXT1"
		inline constexpr std::uint32_t kFourCcDxt3 = 0x33545844u; // "DXT3"
		inline constexpr std::uint32_t kFourCcDxt5 = 0x35545844u; // "DXT5"
		inline constexpr std::uint32_t kFourCcAti1 = 0x31495441u; // "ATI1"
		inline constexpr std::uint32_t kFourCcAti2 = 0x32495441u; // "ATI2"
		inline constexpr std::uint32_t kFourCcDx10 = 0x30315844u; // "DX10"

		inline constexpr std::uint64_t kPlanarFormatMaskLo37 = 0x0080010000100000ULL;
	}

	class grcImage
	{
	public:
		struct VTable
		{
			void* m_Slot00; // 0x142484FA0
			void (*ScalarDeletingDtor)(grcImage* self, std::uint32_t flags); // 0x1419F4890
		};

		VTable* m_VTable;           // 0x0000 (0x1461ECB10)
		char m_Pad0008[0x10];       // 0x0008
		void* m_PixelData;          // 0x0018
		std::uint8_t m_Flags;       // 0x0020 (bit 0 = owns m_PixelData)
		char m_Pad0021[0x0F];       // 0x0021

		static constexpr std::uint32_t kVTableRva = 0x061ECB10u;
		static constexpr std::uint32_t kFnDtorRva = 0x019F4890u;
		static constexpr std::uint32_t kFnValidateImgRva = 0x02478140u;
		static constexpr std::uint32_t kFnInitImageDescRva = 0x0501F4A0u;

		[[nodiscard]] bool OwnsPixelData() const noexcept
		{
			return (m_Flags & 0x01u) != 0u;
		}
	};
	static_assert(sizeof(grcImage) == 0x30);
	static_assert(offsetof(grcImage, m_VTable) == 0x00);
	static_assert(offsetof(grcImage, m_PixelData) == 0x18);
	static_assert(offsetof(grcImage, m_Flags) == 0x20);
}
