#pragma once

#include <cstddef>
#include <cstdint>

namespace rage
{
	struct grcContext
	{
		static constexpr std::uint32_t kTlsContextOffset = 0x12A8u;

		char m_Pad0000[0x0020];                 // 0x00000
		std::uint64_t m_TexDirtyMask;           // 0x00020
		char m_Pad0028[0x0018];                 // 0x00028
		void* m_BoundTextures[3064];            // 0x00040..0x05FF8 (indexed by [group * 8] bytes)
		char m_Pad6000[0x0200];                 // 0x06000
		std::uint16_t m_TexGroupStates[24512];  // 0x06200..0x1217E (indexed by [group * 2] bytes)
		void* m_CommandCallback;                // 0x12180
		char m_Pad12188[0x0008];                // 0x12188
		std::uint32_t m_CmdListIndex;           // 0x12190
		char m_Pad12194[0x018C];                // 0x12194
		void* m_VertexDecl;                     // 0x12320
		void* m_BoundProgram;                   // 0x12328 (grcEffectPassProgram*)
		char m_Pad12330[0x0038];                // 0x12330
		std::uint32_t m_DepthStencilState;      // 0x12368
		std::uint16_t m_BlendState;             // 0x1236C
		std::uint16_t m_RasterizerState;        // 0x1236E
		char m_Pad12370[0x0008];                // 0x12370
		std::uint32_t m_ShaderState;            // 0x12378
		std::uint8_t m_Pad1237C;                // 0x1237C
		std::uint8_t m_PrimState;               // 0x1237D
		char m_Pad1237E[0x006E];                // 0x1237E
		std::uint8_t m_ShadowStates[0x12];      // 0x123EC..0x123FD
		char m_Pad123FE[0x0022];                // 0x123FE
		void* m_VertexBuffer;                   // 0x12420
		char m_Pad12428[0x00F8];                // 0x12428
		std::uint64_t m_DirtyFlags;             // 0x12520..0x12527
		std::uint32_t m_DirtyFlagsHi;           // 0x12528
		std::uint32_t m_Pad1252C;               // 0x1252C
		std::uint32_t m_DrawMode;               // 0x12530
		std::uint32_t m_Pad12534;               // 0x12534
		std::uint32_t m_VertexStride;           // 0x12538
		char m_Pad1253C[0x015C];                // 0x1253C
		std::uint8_t m_DynamicRingState[0x48];  // 0x12698..0x126DF (ring write ptr *0x1475DF1B8, GPU base *0x1475DF138)
		char m_Pad126E0[0x0068];                // 0x126E0
		void* m_CurrentPass;                    // 0x12748
		std::uint32_t m_Pad12750;               // 0x12750
		std::uint32_t m_PassFlags12754;         // 0x12754
		char m_Pad12758[0x0028];                // 0x12758
		std::uint64_t m_State12780;             // 0x12780
		char m_Pad12788[0x0040];                // 0x12788
		std::uint64_t m_State127C8;             // 0x127C8
		char m_Pad127D0[0xD250];                // 0x127D0
		std::uint64_t m_ContextTail1FA20;       // 0x1FA20
	};
	static_assert(offsetof(grcContext, m_TexDirtyMask) == 0x20);
	static_assert(offsetof(grcContext, m_BoundTextures) == 0x40);
	static_assert(offsetof(grcContext, m_TexGroupStates) == 0x6200);
	static_assert(offsetof(grcContext, m_CommandCallback) == 0x12180);
	static_assert(offsetof(grcContext, m_CmdListIndex) == 0x12190);
	static_assert(offsetof(grcContext, m_VertexDecl) == 0x12320);
	static_assert(offsetof(grcContext, m_BoundProgram) == 0x12328);
	static_assert(offsetof(grcContext, m_DepthStencilState) == 0x12368);
	static_assert(offsetof(grcContext, m_BlendState) == 0x1236C);
	static_assert(offsetof(grcContext, m_RasterizerState) == 0x1236E);
	static_assert(offsetof(grcContext, m_ShaderState) == 0x12378);
	static_assert(offsetof(grcContext, m_PrimState) == 0x1237D);
	static_assert(offsetof(grcContext, m_ShadowStates) == 0x123EC);
	static_assert(offsetof(grcContext, m_VertexBuffer) == 0x12420);
	static_assert(offsetof(grcContext, m_DirtyFlags) == 0x12520);
	static_assert(offsetof(grcContext, m_DrawMode) == 0x12530);
	static_assert(offsetof(grcContext, m_VertexStride) == 0x12538);
	static_assert(offsetof(grcContext, m_DynamicRingState) == 0x12698);
	static_assert(offsetof(grcContext, m_CurrentPass) == 0x12748);
	static_assert(offsetof(grcContext, m_PassFlags12754) == 0x12754);
	static_assert(offsetof(grcContext, m_State12780) == 0x12780);
	static_assert(offsetof(grcContext, m_State127C8) == 0x127C8);
	static_assert(offsetof(grcContext, m_ContextTail1FA20) == 0x1FA20);

	namespace grcRenderGlobals
	{
		inline constexpr std::uint32_t kDynRingWritePtrRva = 0x075DF1B8u;   // *0x1475DF1B8
		inline constexpr std::uint32_t kDynRingGpuBaseRva = 0x075DF138u;    // *0x1475DF138
		inline constexpr std::uint32_t kViewportRectPtrRva = 0x09AB3B70u;   // *0x149AB3B70
		inline constexpr std::uint32_t kSpriteStream0Rva = 0x09AB3B80u;     // 0x149AB3B80
		inline constexpr std::uint32_t kSpriteStream1Rva = 0x09AB3BB0u;     // 0x149AB3BB0
		inline constexpr std::uint32_t kSpriteStream2Rva = 0x09AB3BE0u;     // 0x149AB3BE0
		inline constexpr std::uint32_t kSpriteStream3Rva = 0x09AB3C10u;     // 0x149AB3C10

		inline constexpr std::uint32_t kFnGrcBeginRva = 0x0517A290u;           // 0x14517A290
		inline constexpr std::uint32_t kFnGrcEndVerticesRva = 0x0517A220u;     // 0x14517A220
		inline constexpr std::uint32_t kFnGrcDrawRva = 0x04F54050u;            // 0x144F54050
		inline constexpr std::uint32_t kFnGrcDrawImplRva = 0x000BFA70u;        // 0x1400BFA70
		inline constexpr std::uint32_t kFnGrcDirtyTexStateRva = 0x04D9DCB0u;   // 0x144D9DCB0
		inline constexpr std::uint32_t kFnDrawQuad2DNormRva = 0x02619D40u;     // 0x142619D40
		inline constexpr std::uint32_t kFnGetViewportRectRva = 0x043A4A30u;    // 0x1443A4A30
		inline constexpr std::uint32_t kFnDrawSpriteCoreRva = 0x03C34A60u;     // 0x143C34A60
		inline constexpr std::uint32_t kFnSpriteBindRegionRva = 0x029E3880u;   // 0x1429E3880
		inline constexpr std::uint32_t kFnScriptHudRenderPassRva = 0x029E4920u;// 0x1429E4920
	}
}
