#pragma once

#include <cstddef>
#include <cstdint>

namespace rage
{
	class fwEntityHandlePool
	{
	public:
		std::uintptr_t m_Entries;      // 0x0000
		std::uint32_t m_ItemSize;      // 0x0008
		std::uint32_t m_Pad000C;       // 0x000C
		std::uint32_t m_UsedCount;     // 0x0010
		std::uint32_t m_Pad0014;       // 0x0014
		std::uint64_t m_Encryption;    // 0x0018
		std::uint64_t m_FreeSlotIndex; // 0x0020
		std::uint32_t* m_Flags;        // 0x0028
		std::uint32_t m_FlagMask;      // 0x0030
	};

	class fwPedPool
	{
	public:
		char m_Pad0000[0x10];          // 0x0000
		std::uint32_t m_UsedCount;     // 0x0010
	};

	class CPlayerEcsTable
	{
	public:
		char m_Pad0000[0x4A0];         // 0x0000
		std::uintptr_t m_DataBase;     // 0x04A0
		std::uint64_t m_ItemStride;    // 0x04A8
	};

	struct fwEcsComponentTable
	{
		std::uintptr_t m_DataBase;     // +0x00 (m_ItemBase)
		std::uint64_t m_ItemStride;    // +0x08 (byte stride per slot instance)
	};

	class CEcsWorld
	{
	public:
		static constexpr std::uint32_t kVehicleEcsTag = 0x40000u; // Vehicle world: 0x14ABBDFE4 / 0x14ABBDFF0 / 0x14ABBE000
		static constexpr std::uint32_t kPedEcsTag = 0x60000u;     // Ped world:     0x14ABBEECC / 0x14ABBEED8 / 0x14ABBEEE8

		// Ped ECS slots (tag 0x60000)
		static constexpr std::uint32_t kPedRagdollBlockSlot = 0x06u;      //  6 -> 0x060/0x068
		static constexpr std::uint32_t kPedCombatStatsSlot = 0x08u;       //  8 -> 0x080/0x088
		static constexpr std::uint32_t kPedUnderwaterTraitsSlot = 0x0Cu;  // 12 -> 0x0C0/0x0C8
		static constexpr std::uint32_t kPedWeaponAccuracySlot = 0x0Fu;    // 15 -> 0x0F0/0x0F8
		static constexpr std::uint32_t kPedTraitsSlot = 0x12u;            // 18 -> 0x120/0x128
		static constexpr std::uint32_t kWeaponManagerSlot = 0x19u;        // 25 -> 0x190/0x198
		static constexpr std::uint32_t kPedTaskMotionSlot = 0x1Au;        // 26 -> 0x1A0/0x1A8
		static constexpr std::uint32_t kPedGameplayDataSlot = 0x20u;      // 32 -> 0x200/0x208
		static constexpr std::uint32_t kPedHealthFlagSlot = 0x24u;        // 36 -> 0x240/0x248
		static constexpr std::uint32_t kPedIntelligenceSlot = 0x25u;      // 37 -> 0x250/0x258
		static constexpr std::uint32_t kPedAmmoClipSubSlot = 0x26u;       // 38 -> 0x260/0x268
		static constexpr std::uint32_t kPedMotionSlot = 0x2Cu;            // 44 -> 0x2C0/0x2C8
		static constexpr std::uint32_t kPedPhysicsSlot = 0x32u;           // 50 -> 0x320/0x328
		static constexpr std::uint32_t kIsPlayerSlot = 0x33u;             // 51 -> 0x330/0x338 (CPlayerEntityComponent)
		static constexpr std::uint32_t kPlayerComponentSlot = 0x33u;      // 51 -> 0x330/0x338
		static constexpr std::uint32_t kPedRagdollSlot = 0x38u;           // 56 -> 0x380/0x388
		static constexpr std::uint32_t kPedConfigFlagsSlot = 0x40u;       // 64 -> 0x400/0x408
		static constexpr std::uint32_t kPlayerSpecialAbilitySlot = 0x41u; // 65 -> 0x410/0x418
		static constexpr std::uint32_t kPedStaminaSlot = 0x44u;           // 68 -> 0x440/0x448
		static constexpr std::uint32_t kPedTaskSlot = 0x46u;              // 70 -> 0x460/0x468
		static constexpr std::uint32_t kPedVehicleSlot = 0x47u;           // 71 -> 0x470/0x478
		static constexpr std::uint32_t kPlayerInfoSlot = 0x4Au;           // 74 -> 0x4A0/0x4A8
		static constexpr std::uint32_t kPedCombatBoneSlot = 0x4Bu;        // 75 -> 0x4B0/0x4B8
		static constexpr std::uint32_t kPedRagdollControlSlot = 0x4Cu;    // 76 -> 0x4C0/0x4C8

		// Vehicle ECS slots (tag 0x40000)
		static constexpr std::uint32_t kVehicleHandlingSlot = 0x10u;      // 16 -> 0x100/0x108 (0x145056860)
		static constexpr std::uint32_t kVehicleEngineSlot = 0x12u;        // 18 -> 0x120/0x128 (0x1450572A0)
		static constexpr std::uint32_t kVehicleAppearanceSlot = 0x16u;    // 22 -> 0x160/0x168 (0x144EC8C40)
		static constexpr std::uint32_t kVehicleSirenSlot = 0x1Cu;         // 28 -> 0x1C0/0x1C8 (0x144E9DBE0)
		static constexpr std::uint32_t kVehicleCustomizationSlot = 0x1Eu; // 30 -> 0x1E0/0x1E8 (0x144E68150)
		static constexpr std::uint32_t kVehicleWheelManagerSlot = 0x32u;  // 50 -> 0x320/0x328 (0x14515D910)

		const fwEcsComponentTable& GetTable(std::uint32_t slotId) const noexcept
		{
			return reinterpret_cast<const fwEcsComponentTable*>(this)[slotId];
		}

		fwEcsComponentTable& GetTable(std::uint32_t slotId) noexcept
		{
			return reinterpret_cast<fwEcsComponentTable*>(this)[slotId];
		}

		void* ResolveSlotInstance(std::uint32_t ecsEntityId,
			const std::uint16_t* slotMap,
			std::uint32_t slotStride,
			std::uint32_t slotId,
			std::uint32_t expectedTag = kPedEcsTag) const noexcept
		{
			if (!slotMap || slotStride == 0 || (ecsEntityId & 0x3E0000u) != expectedTag)
				return nullptr;

			const std::uint32_t entityIdx = ecsEntityId & 0x1FFFFu;
			const std::uint16_t compIdx = slotMap[static_cast<std::size_t>(entityIdx) * slotStride + slotId];
			if (compIdx == 0xFFFFu)
				return nullptr;

			const auto& table = GetTable(slotId);
			if (!table.m_DataBase || !table.m_ItemStride)
				return nullptr;

			return reinterpret_cast<void*>(table.m_DataBase + static_cast<std::size_t>(compIdx) * table.m_ItemStride);
		}
	};

	class fwEcsGroupDescriptor
	{
	public:
		char m_Pad0000[0x08];              // 0x0000
		void** m_SubProviders;             // 0x0008
		char m_Pad0010[0x04];              // 0x0010
		std::uint32_t m_SlotStride;        // 0x0014
		char m_Pad0018[0x08];              // 0x0018
		const std::uint16_t* m_SlotMap;    // 0x0020
		char m_Pad0028[0x08];              // 0x0028
		fwEcsComponentTable* m_Tables;     // 0x0030
		char m_Pad0038[0x10];              // 0x0038
		std::uint8_t m_DrawHandlerSlot;    // 0x0048
		char m_Pad0049[0x02];              // 0x0049
		std::uint8_t m_ModelPropsSlot;     // 0x004B
		char m_Pad004C[0x01];              // 0x004C
		std::uint8_t m_HealthHolderSlot;   // 0x004D
		char m_Pad004E[0x01];              // 0x004E
		std::uint8_t m_ProofsSlot;         // 0x004F
		char m_Pad0050[0x06];              // 0x0050
		std::uint8_t m_VehicleFlagsSlot;   // 0x0056
		std::uint8_t m_VehicleHealthSlot;  // 0x0057
		char m_Pad0058[0x0E];              // 0x0058
		std::uint8_t m_PhysicalDynamicSlot;// 0x0066
		char m_Pad0067[0x10];              // 0x0067
		std::uint8_t m_VehicleSeatsSlot;   // 0x0077
		char m_Pad0078[0x03];              // 0x0078
		std::uint8_t m_SwimmingSlot;       // 0x007B
		char m_Pad007C[0x1BC];             // 0x007C

		void* ResolveSlot(std::uint32_t ecsEntityId, std::uint8_t slotByte) const noexcept
		{
			if (!m_SlotStride || !m_SlotMap || !m_Tables || slotByte == 0xFFu)
				return nullptr;

			const std::uint32_t entityIdx = ecsEntityId & 0x1FFFFu;
			const std::uint16_t compIdx = m_SlotMap[static_cast<std::size_t>(entityIdx) * m_SlotStride + slotByte];
			if (compIdx == 0xFFFFu)
				return nullptr;

			const auto& table = m_Tables[slotByte];
			if (!table.m_DataBase || !table.m_ItemStride)
				return nullptr;

			return reinterpret_cast<void*>(table.m_DataBase + static_cast<std::size_t>(compIdx) * table.m_ItemStride);
		}
	};
	static_assert(offsetof(fwEcsGroupDescriptor, m_SubProviders) == 0x08);
	static_assert(offsetof(fwEcsGroupDescriptor, m_SlotStride) == 0x14);
	static_assert(offsetof(fwEcsGroupDescriptor, m_SlotMap) == 0x20);
	static_assert(offsetof(fwEcsGroupDescriptor, m_Tables) == 0x30);
	static_assert(offsetof(fwEcsGroupDescriptor, m_DrawHandlerSlot) == 0x48);
	static_assert(offsetof(fwEcsGroupDescriptor, m_ModelPropsSlot) == 0x4B);
	static_assert(offsetof(fwEcsGroupDescriptor, m_HealthHolderSlot) == 0x4D);
	static_assert(offsetof(fwEcsGroupDescriptor, m_ProofsSlot) == 0x4F);
	static_assert(offsetof(fwEcsGroupDescriptor, m_VehicleFlagsSlot) == 0x56);
	static_assert(offsetof(fwEcsGroupDescriptor, m_VehicleHealthSlot) == 0x57);
	static_assert(offsetof(fwEcsGroupDescriptor, m_PhysicalDynamicSlot) == 0x66);
	static_assert(offsetof(fwEcsGroupDescriptor, m_VehicleSeatsSlot) == 0x77);
	static_assert(offsetof(fwEcsGroupDescriptor, m_SwimmingSlot) == 0x7B);
	static_assert(sizeof(fwEcsGroupDescriptor) == 0x238);

	struct fwPedEcsContext
	{
		const CEcsWorld* m_PedWorld = nullptr;
		const std::uint16_t* m_PedSlotMap = nullptr;
		std::uint32_t m_PedSlotStride = 0;
		const fwEcsGroupDescriptor* m_Groups = nullptr;

		bool IsPedValid() const noexcept
		{
			return m_PedWorld != nullptr && m_PedSlotMap != nullptr && m_PedSlotStride != 0u;
		}

		bool HasGroups() const noexcept
		{
			return m_Groups != nullptr;
		}
	};
}
