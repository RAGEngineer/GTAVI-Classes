#pragma once

#include "../entity/fwEntity.hpp"
#include "../player/CPlayerInfo.hpp"
#include "../rage/fwBasePool.hpp"
#include "../rage/scrNativeCallContext.hpp"
#include "CPedGameplayData.hpp"
#include "CPedHealthData.hpp"
#include "CPedIntelligence.hpp"
#include "CPedMotion.hpp"
#include "CPedTask.hpp"
#include "CPedWeaponManager.hpp"
#include <cstddef>
#include <cstdint>

class CPed : public rage::fwEntity
{
public:
	static constexpr std::uint32_t kEcsWeaponManagerSlot = rage::CEcsWorld::kWeaponManagerSlot;             // 0x19
	static constexpr std::uint32_t kEcsIsPlayerSlot = rage::CEcsWorld::kIsPlayerSlot;                       // 0x33
	static constexpr std::uint32_t kEcsPlayerComponentSlot = rage::CEcsWorld::kPlayerComponentSlot;         // 0x33
	static constexpr std::uint32_t kEcsPlayerSpecialAbilitySlot = rage::CEcsWorld::kPlayerSpecialAbilitySlot; // 0x41
	static constexpr std::uint32_t kEcsPlayerInfoSlot = rage::CEcsWorld::kPlayerInfoSlot;                   // 0x4A

	CPedWeaponManager* ResolveWeaponManager(const rage::CEcsWorld& ecsWorld,
		const std::uint16_t* slotMap,
		std::uint32_t slotStride) const noexcept
	{
		return static_cast<CPedWeaponManager*>(
			ecsWorld.ResolveSlotInstance(m_EcsEntityId, slotMap, slotStride, kEcsWeaponManagerSlot));
	}

	CPlayerEntityComponent* ResolvePlayerComponent(const rage::CEcsWorld& ecsWorld,
		const std::uint16_t* slotMap,
		std::uint32_t slotStride) const noexcept
	{
		return static_cast<CPlayerEntityComponent*>(
			ecsWorld.ResolveSlotInstance(m_EcsEntityId, slotMap, slotStride, kEcsPlayerComponentSlot));
	}

	CPlayerSpecialAbilityComponent* ResolveSpecialAbility(const rage::CEcsWorld& ecsWorld,
		const std::uint16_t* slotMap,
		std::uint32_t slotStride) const noexcept
	{
		return static_cast<CPlayerSpecialAbilityComponent*>(
			ecsWorld.ResolveSlotInstance(m_EcsEntityId, slotMap, slotStride, kEcsPlayerSpecialAbilitySlot));
	}

	CPlayerInfo* ResolvePlayerInfo(const rage::CEcsWorld& ecsWorld,
		const std::uint16_t* slotMap,
		std::uint32_t slotStride) const noexcept
	{
		return static_cast<CPlayerInfo*>(
			ecsWorld.ResolveSlotInstance(m_EcsEntityId, slotMap, slotStride, kEcsPlayerInfoSlot));
	}

	bool IsPlayerEcs(const rage::CEcsWorld& ecsWorld,
		const std::uint16_t* slotMap,
		std::uint32_t slotStride) const noexcept
	{
		if (!slotMap || slotStride == 0 || (m_EcsEntityId & 0x3E0000u) != 0x60000u)
			return false;

		const std::uint32_t entityIdx = m_EcsEntityId & 0x1FFFFu;
		const std::uint16_t compIdx = slotMap[static_cast<std::size_t>(entityIdx) * slotStride + kEcsIsPlayerSlot];
		if (compIdx == 0xFFFFu)
			return false;

		return ecsWorld.GetTable(kEcsIsPlayerSlot).m_DataBase != 0;
	}
};
