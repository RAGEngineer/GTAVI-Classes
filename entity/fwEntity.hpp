#pragma once

#include "../rage/vector.hpp"
#include <cstddef>
#include <cstdint>

namespace rage
{
	enum class EntityType : std::uint8_t
	{
		Vehicle = 2,
		Ped = 3,
		Object = 4
	};

	struct fwDynamicEntityData
	{
		char m_Pad0000[0x5C];                  // 0x0000
		std::uint32_t m_ModelIndex;            // 0x005C (fwModelId)
		void* m_ModelInfo;                     // 0x0060 (CBaseModelInfo*)
		char m_Pad0068[0x1FC];                 // 0x0068
		std::uint32_t m_SpeciesHash;           // 0x0264
		char m_Pad0268[0x28];                  // 0x0268
		std::uint32_t m_DefaultVariationHash;  // 0x0290
	};
	static_assert(offsetof(fwDynamicEntityData, m_ModelIndex) == 0x5C);
	static_assert(offsetof(fwDynamicEntityData, m_ModelInfo) == 0x60);
	static_assert(offsetof(fwDynamicEntityData, m_SpeciesHash) == 0x264);
	static_assert(offsetof(fwDynamicEntityData, m_DefaultVariationHash) == 0x290);

	class fwEntity
	{
	public:
		static constexpr std::uint32_t kFlagVisible = (1u << 0);        // 0x00000001
		static constexpr std::uint32_t kFlagAlphaCustom = (1u << 10);   // 0x00000400
		static constexpr std::uint32_t kFlagAlphaSkin = (1u << 12);     // 0x00001000
		static constexpr std::uint32_t kFlagAlphaZero = (1u << 25);     // 0x02000000
		static constexpr std::uint32_t kFlagsExAlphaActive = (1u << 6); // 0x00000040 (in m_EntityFlagsEx)

		bool IsA(std::uint32_t rttiHash) noexcept
		{
			auto* const* vtbl = *reinterpret_cast<void* const* const*>(this);
			if (!vtbl || !vtbl[1])
				return false;

			using IsAFn = bool(*)(void*, std::uint32_t);
			return reinterpret_cast<IsAFn>(vtbl[1])(this, rttiHash);
		}

		static constexpr std::uint32_t kDynamicEntityRttiHash = 0x291DD2F1u;
		static constexpr std::uint32_t kEntityRttiHash = 0x9423CDDBu;

		void* m_VTable;                    // 0x0000
		char m_Pad0008[0x18];              // 0x0008
		fwDynamicEntityData* m_DynData;    // 0x0020
		void* m_DrawData;                  // 0x0028 (fwDrawData*)
		EntityType m_EntityType;           // 0x0030 (2 = Vehicle, 3 = Ped, 4 = Object)
		std::uint8_t m_Flags1;             // 0x0031
		char m_Pad0032[0x02];              // 0x0032
		std::uint32_t m_Flags;             // 0x0034 (visibility & render flags)
		std::uintptr_t m_PhysicsCollider;  // 0x0038 (phCollider*; byte +0x18 bit 6 = NoGravity)
		vector4 m_Right;                   // 0x0040
		vector4 m_Forward;                 // 0x0050
		vector4 m_Up;                      // 0x0060 (up.z at +0x68)
		vector4 m_PackedPosition;          // 0x0070 (sector-quantized coords)
		char m_Pad0080[0x1C];              // 0x0080
		std::uint32_t m_EcsEntityId;       // 0x009C
		char m_Pad00A0[0x20];              // 0x00A0
		std::uint16_t m_ArchetypeId;       // 0x00C0
		char m_Pad00C2[0x26];              // 0x00C2
		std::uint32_t m_EntityFlagsEx;     // 0x00E8
		char m_Pad00EC[0x0E];              // 0x00EC
		std::uint8_t m_SubType;            // 0x00FA

		std::uint32_t GetEcsEntityIndex() const noexcept
		{
			return m_EcsEntityId & 0x1FFFFu;
		}

		std::uint32_t GetEcsGroupIndex() const noexcept
		{
			return (m_EcsEntityId >> 17) & 0x1Fu;
		}

		bool HasValidEcsEntityId() const noexcept
		{
			return (m_EcsEntityId & 0x3E0000u) == 0x60000u && GetEcsEntityIndex() != 0x1FFFFu;
		}

		bool IsPed() const noexcept
		{
			return m_EntityType == EntityType::Ped;
		}

		bool IsVehicle() const noexcept
		{
			return m_EntityType == EntityType::Vehicle;
		}

		bool IsObject() const noexcept
		{
			return m_EntityType == EntityType::Object;
		}

		bool IsVisible() const noexcept
		{
			return (m_Flags & kFlagVisible) != 0u;
		}

		void SetVisibleFlag(bool visible) noexcept
		{
			if (visible)
				m_Flags |= kFlagVisible;
			else
				m_Flags &= ~kFlagVisible;
		}

		bool HasGravity() const noexcept
		{
			if (!m_PhysicsCollider)
				return true;
			const auto* gravityByte = reinterpret_cast<const std::uint8_t*>(m_PhysicsCollider + 0x18);
			return (*gravityByte & 0x40u) == 0u;
		}

		void SetGravityFlag(bool enable) noexcept
		{
			if (!m_PhysicsCollider)
				return;
			auto* gravityByte = reinterpret_cast<std::uint8_t*>(m_PhysicsCollider + 0x18);
			if (enable)
				*gravityByte &= static_cast<std::uint8_t>(~0x40u);
			else
				*gravityByte |= 0x40u;
		}

		vector3 GetForwardVector() const noexcept
		{
			return vector3{ m_Forward.x, m_Forward.y, m_Forward.z };
		}

		std::uint32_t GetSpeciesHash() const noexcept
		{
			return m_DynData ? m_DynData->m_SpeciesHash : 0u;
		}
	};
	static_assert(offsetof(fwEntity, m_DrawData) == 0x28);
	static_assert(offsetof(fwEntity, m_EntityType) == 0x30);
	static_assert(offsetof(fwEntity, m_Flags) == 0x34);
	static_assert(offsetof(fwEntity, m_PhysicsCollider) == 0x38);
	static_assert(offsetof(fwEntity, m_EcsEntityId) == 0x9C);
	static_assert(offsetof(fwEntity, m_ArchetypeId) == 0xC0);
	static_assert(offsetof(fwEntity, m_EntityFlagsEx) == 0xE8);
	static_assert(offsetof(fwEntity, m_SubType) == 0xFA);
}
