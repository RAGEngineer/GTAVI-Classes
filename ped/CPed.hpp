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
	static constexpr std::uint32_t kEcsRagdollBlockSlot = rage::CEcsWorld::kPedRagdollBlockSlot;             // 0x06
	static constexpr std::uint32_t kEcsWeaponAccuracySlot = rage::CEcsWorld::kPedWeaponAccuracySlot;         // 0x0F
	static constexpr std::uint32_t kEcsTraitsSlot = rage::CEcsWorld::kPedTraitsSlot;                         // 0x12
	static constexpr std::uint32_t kEcsWeaponManagerSlot = rage::CEcsWorld::kWeaponManagerSlot;              // 0x19
	static constexpr std::uint32_t kEcsGameplayDataSlot = rage::CEcsWorld::kPedGameplayDataSlot;             // 0x20
	static constexpr std::uint32_t kEcsIntelligenceSlot = rage::CEcsWorld::kPedIntelligenceSlot;             // 0x25
	static constexpr std::uint32_t kEcsMotionSlot = rage::CEcsWorld::kPedMotionSlot;                         // 0x2C
	static constexpr std::uint32_t kEcsPhysicsSlot = rage::CEcsWorld::kPedPhysicsSlot;                       // 0x32
	static constexpr std::uint32_t kEcsIsPlayerSlot = rage::CEcsWorld::kIsPlayerSlot;                        // 0x33
	static constexpr std::uint32_t kEcsPlayerComponentSlot = rage::CEcsWorld::kPlayerComponentSlot;          // 0x33
	static constexpr std::uint32_t kEcsRagdollSlot = rage::CEcsWorld::kPedRagdollSlot;                       // 0x38
	static constexpr std::uint32_t kEcsConfigFlagsSlot = rage::CEcsWorld::kPedConfigFlagsSlot;               // 0x40
	static constexpr std::uint32_t kEcsPlayerSpecialAbilitySlot = rage::CEcsWorld::kPlayerSpecialAbilitySlot; // 0x41
	static constexpr std::uint32_t kEcsStaminaSlot = rage::CEcsWorld::kPedStaminaSlot;                       // 0x44
	static constexpr std::uint32_t kEcsTaskSlot = rage::CEcsWorld::kPedTaskSlot;                             // 0x46
	static constexpr std::uint32_t kEcsVehicleSlot = rage::CEcsWorld::kPedVehicleSlot;                       // 0x47
	static constexpr std::uint32_t kEcsPlayerInfoSlot = rage::CEcsWorld::kPlayerInfoSlot;                    // 0x4A

private:
	template <typename T>
	T* ResolvePedComponent(const rage::fwPedEcsContext& ctx, std::uint32_t slotId) const noexcept
	{
		if (!ctx.IsPedValid())
			return nullptr;
		return static_cast<T*>(ctx.m_PedWorld->ResolveSlotInstance(
			m_EcsEntityId, ctx.m_PedSlotMap, ctx.m_PedSlotStride, slotId));
	}

public:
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

	// Context-based Ped ECS component resolvers
	CPedRagdollBlockingComponent* ResolveRagdollBlocking(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPedRagdollBlockingComponent>(ctx, kEcsRagdollBlockSlot); }
	CPedWeaponAccuracyState* ResolveWeaponAccuracy(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPedWeaponAccuracyState>(ctx, kEcsWeaponAccuracySlot); }
	CPedTraitsComponent* ResolveTraits(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPedTraitsComponent>(ctx, kEcsTraitsSlot); }
	CPedWeaponManager* ResolveWeaponManager(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPedWeaponManager>(ctx, kEcsWeaponManagerSlot); }
	CPedGameplayData* ResolveGameplayData(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPedGameplayData>(ctx, kEcsGameplayDataSlot); }
	CPedIntelligence* ResolveIntelligence(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPedIntelligence>(ctx, kEcsIntelligenceSlot); }
	CPedMotionComponent* ResolveMotion(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPedMotionComponent>(ctx, kEcsMotionSlot); }
	CPedPhysicsComponent* ResolvePhysics(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPedPhysicsComponent>(ctx, kEcsPhysicsSlot); }
	CPlayerEntityComponent* ResolvePlayerComponent(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPlayerEntityComponent>(ctx, kEcsPlayerComponentSlot); }
	CPedRagdollComponent* ResolveRagdoll(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPedRagdollComponent>(ctx, kEcsRagdollSlot); }
	CPedConfigFlags* ResolveConfigFlags(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPedConfigFlags>(ctx, kEcsConfigFlagsSlot); }
	CPlayerSpecialAbilityComponent* ResolveSpecialAbility(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPlayerSpecialAbilityComponent>(ctx, kEcsPlayerSpecialAbilitySlot); }
	CPedStaminaComponent* ResolveStamina(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPedStaminaComponent>(ctx, kEcsStaminaSlot); }
	CPedTaskComponent* ResolveTaskComponent(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPedTaskComponent>(ctx, kEcsTaskSlot); }
	CPedVehicleComponent* ResolveVehicleComponent(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPedVehicleComponent>(ctx, kEcsVehicleSlot); }
	CPlayerInfo* ResolvePlayerInfo(const rage::fwPedEcsContext& ctx) const noexcept { return ResolvePedComponent<CPlayerInfo>(ctx, kEcsPlayerInfoSlot); }

	bool IsPlayerEcs(const rage::fwPedEcsContext& ctx) const noexcept
	{
		return ctx.IsPedValid() && IsPlayerEcs(*ctx.m_PedWorld, ctx.m_PedSlotMap, ctx.m_PedSlotStride);
	}

	// Context-based Entity Group ECS component resolvers
	CProofsComponent* ResolveProofs(const rage::fwPedEcsContext& ctx) const noexcept
	{
		if (!ctx.HasGroups())
			return nullptr;
		const auto& desc = ctx.m_Groups[GetEcsGroupIndex()];
		return static_cast<CProofsComponent*>(desc.ResolveSlot(m_EcsEntityId, desc.m_ProofsSlot));
	}

	CPedHealthHolder* ResolveHealthHolder(const rage::fwPedEcsContext& ctx) const noexcept
	{
		if (!ctx.HasGroups())
			return nullptr;
		const auto& desc = ctx.m_Groups[GetEcsGroupIndex()];
		return static_cast<CPedHealthHolder*>(desc.ResolveSlot(m_EcsEntityId, desc.m_HealthHolderSlot));
	}

	CPedHealthSubHolder* ResolveHealthSubHolder(const rage::fwPedEcsContext& ctx) const noexcept
	{
		auto* holder = ResolveHealthHolder(ctx);
		return holder ? holder->m_SubHolder : nullptr;
	}

	CPedHealthData* ResolveHealthData(const rage::fwPedEcsContext& ctx) const noexcept
	{
		auto* sub = ResolveHealthSubHolder(ctx);
		return sub ? sub->m_HealthData : nullptr;
	}

	CPedSwimmingComponent* ResolveSwimming(const rage::fwPedEcsContext& ctx) const noexcept
	{
		if (!ctx.HasGroups())
			return nullptr;
		const auto& desc = ctx.m_Groups[GetEcsGroupIndex()];
		return static_cast<CPedSwimmingComponent*>(desc.ResolveSlot(m_EcsEntityId, desc.m_SwimmingSlot));
	}

	// Godmode & Proofs
	bool SetGodmode(const rage::fwPedEcsContext& ctx, bool enabled) noexcept
	{
		bool applied = false;
		if (auto* proofs = ResolveProofs(ctx))
		{
			proofs->SetAllProofs(enabled);
			applied = true;
		}
		if (auto* holder = ResolveHealthHolder(ctx))
		{
			holder->SetInvincibleFlags(enabled);
			applied = true;
		}
		if (auto* flags = ResolveConfigFlags(ctx))
		{
			flags->SetConfigFlag(CPedConfigFlags::kFlagInvincible, enabled);
		}
		return applied;
	}

	bool IsGodmode(const rage::fwPedEcsContext& ctx) const noexcept
	{
		if (auto* proofs = ResolveProofs(ctx))
			return proofs->HasProof(CProofsComponent::kAllGodmodeProofs);
		if (auto* flags = ResolveConfigFlags(ctx))
			return flags->GetConfigFlag(CPedConfigFlags::kFlagInvincible);
		return false;
	}

	bool SetProofs(const rage::fwPedEcsContext& ctx, std::uint32_t proofMask, bool enabled) noexcept
	{
		auto* proofs = ResolveProofs(ctx);
		if (!proofs)
			return false;
		proofs->SetProof(proofMask, enabled);
		return true;
	}

	// Health & Underwater Time
	float GetHealth(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* health = ResolveHealthData(ctx);
		return health ? health->GetTotalEntryHealth() : 0.0f;
	}

	float GetMaxHealth(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* health = ResolveHealthData(ctx);
		return health ? health->m_MaxHealth : 0.0f;
	}

	bool SetHealth(const rage::fwPedEcsContext& ctx, float healthValue) noexcept
	{
		auto* health = ResolveHealthData(ctx);
		if (!health)
			return false;
		health->SetHealth(healthValue);
		return true;
	}

	bool SetMaxHealth(const rage::fwPedEcsContext& ctx, float maxHealthValue) noexcept
	{
		auto* health = ResolveHealthData(ctx);
		if (!health)
			return false;
		health->SetMaxHealth(maxHealthValue);
		return true;
	}

	bool SetHealthRechargeMultiplier(const rage::fwPedEcsContext& ctx, float multiplier) noexcept
	{
		auto* sub = ResolveHealthSubHolder(ctx);
		if (!sub)
			return false;
		sub->m_HealthRechargeMultiplier = multiplier;
		return true;
	}

	bool SetMaxTimeUnderwater(const rage::fwPedEcsContext& ctx, float seconds) noexcept
	{
		auto* sub = ResolveHealthSubHolder(ctx);
		if (!sub)
			return false;
		sub->m_MaxTimeUnderwater = seconds;
		return true;
	}

	// Stamina
	float GetStamina(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* stamina = ResolveStamina(ctx);
		return stamina ? stamina->m_Values.m_Stamina : 0.0f;
	}

	float GetMaxStamina(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* stamina = ResolveStamina(ctx);
		return stamina ? stamina->m_Values.m_MaxStamina : 0.0f;
	}

	bool RestoreStamina(const rage::fwPedEcsContext& ctx) noexcept
	{
		auto* stamina = ResolveStamina(ctx);
		if (!stamina)
			return false;
		stamina->RestoreFull();
		return true;
	}

	bool SetStaminaMultipliers(const rage::fwPedEcsContext& ctx, float depletionMult, float rechargeMult) noexcept
	{
		auto* intel = ResolveIntelligence(ctx);
		if (!intel)
			return false;
		intel->m_StaminaDepletionMultiplier = depletionMult;
		intel->m_StaminaRechargeMultiplier = rechargeMult;
		return true;
	}

	// Movement, Ragdoll, Config Flags & Physics
	bool SetMoveRateOverride(const rage::fwPedEcsContext& ctx, float rate) noexcept
	{
		auto* motion = ResolveMotion(ctx);
		if (!motion)
			return false;
		motion->SetMoveRateOverride(rate);
		return true;
	}

	bool SetConfigFlag(const rage::fwPedEcsContext& ctx, std::uint32_t flagId, bool value) noexcept
	{
		auto* flags = ResolveConfigFlags(ctx);
		if (!flags)
			return false;
		flags->SetConfigFlag(flagId, value);
		return true;
	}

	bool GetConfigFlag(const rage::fwPedEcsContext& ctx, std::uint32_t flagId) const noexcept
	{
		const auto* flags = ResolveConfigFlags(ctx);
		return flags ? flags->GetConfigFlag(flagId) : false;
	}

	bool SetCanRagdollFromPlayerImpact(const rage::fwPedEcsContext& ctx, bool canRagdoll) noexcept
	{
		return SetConfigFlag(ctx, CPedConfigFlags::kFlagCantRagdollFromPlayerImpact, !canRagdoll);
	}

	bool SetPhysicsGravity(const rage::fwPedEcsContext& ctx, bool enabled) noexcept
	{
		SetGravityFlag(enabled);
		if (auto* phys = ResolvePhysics(ctx))
		{
			phys->SetNoGravity(!enabled);
			return true;
		}
		return m_PhysicsCollider != 0;
	}

	bool SetPhysicsCollision(const rage::fwPedEcsContext& ctx, bool enabled) noexcept
	{
		auto* phys = ResolvePhysics(ctx);
		if (!phys)
			return false;
		phys->SetNoCollision(!enabled);
		return true;
	}

	// Player Info & Weapons
	bool SetPoliceIgnore(const rage::fwPedEcsContext& ctx, bool ignore) noexcept
	{
		auto* pi = ResolvePlayerInfo(ctx);
		if (!pi)
			return false;
		pi->SetPoliceIgnore(ignore);
		return true;
	}

	bool SetEveryoneIgnore(const rage::fwPedEcsContext& ctx, bool ignore) noexcept
	{
		auto* pi = ResolvePlayerInfo(ctx);
		if (!pi)
			return false;
		pi->SetEveryoneIgnore(ignore);
		return true;
	}

	bool SetDisableWanted(const rage::fwPedEcsContext& ctx, bool disable) noexcept
	{
		auto* pi = ResolvePlayerInfo(ctx);
		if (!pi)
			return false;
		pi->SetDisableWanted(disable);
		if (disable)
			pi->m_WantedLevel = 0u;
		return true;
	}

	std::uint32_t GetWantedLevel(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* pi = ResolvePlayerInfo(ctx);
		return pi ? pi->m_WantedLevel : 0u;
	}

	bool SetWantedLevel(const rage::fwPedEcsContext& ctx, std::uint32_t level) noexcept
	{
		auto* pi = ResolvePlayerInfo(ctx);
		if (!pi)
			return false;
		pi->m_WantedLevel = level;
		return true;
	}

	bool SetInfiniteAmmoClip(const rage::fwPedEcsContext& ctx, bool enabled) noexcept
	{
		auto* acc = ResolveWeaponAccuracy(ctx);
		if (!acc)
			return false;
		acc->SetInfiniteAmmoClip(enabled);
		return true;
	}

	// State Queries
	bool IsJumping(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* intel = ResolveIntelligence(ctx);
		return intel ? intel->IsJumping() : false;
	}

	bool IsFalling(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* intel = ResolveIntelligence(ctx);
		return intel ? intel->IsFalling() : false;
	}

	bool IsSprinting(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* motion = ResolveMotion(ctx);
		return motion ? motion->IsSprinting() : false;
	}

	bool IsSwimming(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* phys = ResolvePhysics(ctx);
		return phys ? phys->IsSwimmingFlagSet() : false;
	}

	bool IsSwimmingUnderwater(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* swim = ResolveSwimming(ctx);
		return swim ? swim->IsSwimming() : false;
	}

	bool IsRagdoll(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* rag = ResolveRagdoll(ctx);
		return rag ? rag->IsRagdoll() : false;
	}

	bool IsShooting(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* intel = ResolveIntelligence(ctx);
		return intel ? intel->IsShooting() : false;
	}

	bool IsReloading(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* gp = ResolveGameplayData(ctx);
		return gp ? gp->IsReloading() : false;
	}

	bool IsInVehicle(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* veh = ResolveVehicleComponent(ctx);
		return veh ? veh->IsInVehicle() : false;
	}

	void* GetCurrentVehiclePtr(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* veh = ResolveVehicleComponent(ctx);
		return veh ? veh->m_CurrentVehicle : nullptr;
	}

	void* GetLastVehiclePtr(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* veh = ResolveVehicleComponent(ctx);
		return veh ? veh->m_LastVehicle : nullptr;
	}

	std::uint32_t GetPrimaryWeaponHash(const rage::fwPedEcsContext& ctx) const noexcept
	{
		const auto* wm = ResolveWeaponManager(ctx);
		return wm ? wm->GetPrimaryWeaponHash() : 0u;
	}
};
