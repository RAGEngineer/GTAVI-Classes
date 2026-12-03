#pragma once

#include <cstdint>

namespace rage
{
#pragma pack(push, 1)
	struct BMFontGlyph
	{
		std::uint16_t id;            // 0x0000
		std::uint16_t x;             // 0x0002
		std::uint16_t y;             // 0x0004
		std::uint16_t kernStart;     // 0x0006
		std::uint8_t width;          // 0x0008
		std::uint8_t height;         // 0x0009
		std::uint8_t xoffsetPlus16;  // 0x000A
		std::uint8_t yoffsetPlus16;  // 0x000B
		std::uint8_t xadvance;       // 0x000C
		std::uint8_t kernCount;      // 0x000D
	};
	static_assert(sizeof(BMFontGlyph) == 14);

	struct grcQuadVertex
	{
		float x;                       // 0x0000
		float y;                       // 0x0004
		float pad[4];                  // 0x0008 ({ 0.f, 0.f, 0.f, -1.f })
		std::uint32_t abgr;            // 0x0018
		float u;                       // 0x001C
		float v;                       // 0x0020
	};
	static_assert(sizeof(grcQuadVertex) == 0x24);

	struct grcSpriteVertex
	{
		float x;                       // 0x0000
		float y;                       // 0x0004
		float z;                       // 0x0008
		std::uint32_t abgr;            // 0x000C
		float u;                       // 0x0010
		float v;                       // 0x0014
	};
	static_assert(sizeof(grcSpriteVertex) == 0x18);

	struct DdsPixelFormat
	{
		std::uint32_t size;
		std::uint32_t flags;
		std::uint32_t fourCC;
		std::uint32_t rgbBitCount;
		std::uint32_t rBitMask;
		std::uint32_t gBitMask;
		std::uint32_t bBitMask;
		std::uint32_t aBitMask;
	};

	struct DdsHeader
	{
		std::uint32_t size;
		std::uint32_t flags;
		std::uint32_t height;
		std::uint32_t width;
		std::uint32_t pitchOrLinearSize;
		std::uint32_t depth;
		std::uint32_t mipMapCount;
		std::uint32_t reserved1[11];
		DdsPixelFormat ddspf;
		std::uint32_t caps;
		std::uint32_t caps2;
		std::uint32_t caps3;
		std::uint32_t caps4;
		std::uint32_t reserved2;
	};
	static_assert(sizeof(DdsHeader) == 124);
#pragma pack(pop)

	struct BMFontData
	{
		void* texture;                 // 0x0000
		const BMFontGlyph* glyphs;     // 0x0008
		const void* kerning;           // 0x0010
		void* shaderPass;              // 0x0018
		float invTexW;                 // 0x0020
		float invTexH;                 // 0x0024
		float invLineH;                // 0x0028
		std::uint16_t glyphCount;      // 0x002C
		std::uint16_t pad2E;           // 0x002E
		std::uint32_t pad30;           // 0x0030
		std::uint16_t lineHeight;      // 0x0034
		std::uint16_t base;            // 0x0036
	};
	static_assert(sizeof(BMFontData) == 0x38);

	struct CDisplayResolution
	{
		std::uint32_t m_Width;         // 0x0000
		std::uint32_t m_Height;        // 0x0004
	};
	static_assert(sizeof(CDisplayResolution) == 0x08);
}
