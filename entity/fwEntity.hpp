#pragma once

#include "../rage/vector.hpp"
#include <cstddef>
#include <cstdint>

namespace rage
{
	enum class EntityType : std::uint8_t
	{
		Vehicle = 2,
		Ped = 3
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
		char m_Pad0028[0x08];              // 0x0028
		EntityType m_EntityType;           // 0x0030 (3 = Ped)
		std::uint8_t m_Flags1;             // 0x0031
		char m_Pad0032[0x06];              // 0x0032
		std::uint64_t m_TransformHandle;   // 0x0038
		vector4 m_Right;                   // 0x0040
		vector4 m_Forward;                 // 0x0050
		vector4 m_Up;                      // 0x0060 (up.z at +0x68)
		vector4 m_PackedPosition;          // 0x0070
		char m_Pad0080[0x1C];              // 0x0080
		std::uint32_t m_EcsEntityId;       // 0x009C
		char m_Pad00A0[0x5A];              // 0x00A0
		std::uint8_t m_SubType;            // 0x00FA

		std::uint32_t GetEcsEntityIndex() const noexcept
		{
			return m_EcsEntityId & 0x1FFFFu;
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

		std::uint32_t GetSpeciesHash() const noexcept
		{
			return m_DynData ? m_DynData->m_SpeciesHash : 0u;
		}
	};
}
