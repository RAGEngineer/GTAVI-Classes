#pragma once

#include "../entity/fwEntity.hpp"
#include "../modelinfo/CVehicleModelInfo.hpp"
#include "../rage/fwBasePool.hpp"
#include "CVehicleAppearance.hpp"
#include "CVehicleDamage.hpp"
#include "CVehicleHandling.hpp"
#include "CVehicleSeatManager.hpp"
#include "CVehicleWheel.hpp"
#include <cstddef>
#include <cstdint>

class CVehicleMotionComponent
{
public:
	char m_Pad0000[0x44C];             // 0x0000
	float m_ForwardSpeed;              // 0x044C
};
static_assert(offsetof(CVehicleMotionComponent, m_ForwardSpeed) == 0x44C);

class CVehicle : public rage::fwEntity
{
public:
	static constexpr std::uint32_t kEcsHandlingSlot = rage::CEcsWorld::kVehicleHandlingSlot;           // 0x10
	static constexpr std::uint32_t kEcsEngineSlot = rage::CEcsWorld::kVehicleEngineSlot;               // 0x12
	static constexpr std::uint32_t kEcsAppearanceSlot = rage::CEcsWorld::kVehicleAppearanceSlot;       // 0x16
	static constexpr std::uint32_t kEcsSirenSlot = rage::CEcsWorld::kVehicleSirenSlot;                 // 0x1C
	static constexpr std::uint32_t kEcsCustomizationSlot = rage::CEcsWorld::kVehicleCustomizationSlot; // 0x1E
	static constexpr std::uint32_t kEcsWheelManagerSlot = rage::CEcsWorld::kVehicleWheelManagerSlot;   // 0x32

	CVehicleHandlingComponent* ResolveHandling(const rage::CEcsWorld& vehicleEcsWorld,
		const std::uint16_t* slotMap,
		std::uint32_t slotStride) const noexcept
	{
		return static_cast<CVehicleHandlingComponent*>(vehicleEcsWorld.ResolveSlotInstance(
			m_EcsEntityId, slotMap, slotStride, kEcsHandlingSlot, rage::CEcsWorld::kVehicleEcsTag));
	}

	CVehicleEngineComponent* ResolveEngine(const rage::CEcsWorld& vehicleEcsWorld,
		const std::uint16_t* slotMap,
		std::uint32_t slotStride) const noexcept
	{
		return static_cast<CVehicleEngineComponent*>(vehicleEcsWorld.ResolveSlotInstance(
			m_EcsEntityId, slotMap, slotStride, kEcsEngineSlot, rage::CEcsWorld::kVehicleEcsTag));
	}

	CVehicleAppearanceComponent* ResolveAppearance(const rage::CEcsWorld& vehicleEcsWorld,
		const std::uint16_t* slotMap,
		std::uint32_t slotStride) const noexcept
	{
		return static_cast<CVehicleAppearanceComponent*>(vehicleEcsWorld.ResolveSlotInstance(
			m_EcsEntityId, slotMap, slotStride, kEcsAppearanceSlot, rage::CEcsWorld::kVehicleEcsTag));
	}

	CVehicleSirenComponent* ResolveSiren(const rage::CEcsWorld& vehicleEcsWorld,
		const std::uint16_t* slotMap,
		std::uint32_t slotStride) const noexcept
	{
		return static_cast<CVehicleSirenComponent*>(vehicleEcsWorld.ResolveSlotInstance(
			m_EcsEntityId, slotMap, slotStride, kEcsSirenSlot, rage::CEcsWorld::kVehicleEcsTag));
	}

	CVehicleCustomizationComponent* ResolveCustomization(const rage::CEcsWorld& vehicleEcsWorld,
		const std::uint16_t* slotMap,
		std::uint32_t slotStride) const noexcept
	{
		return static_cast<CVehicleCustomizationComponent*>(vehicleEcsWorld.ResolveSlotInstance(
			m_EcsEntityId, slotMap, slotStride, kEcsCustomizationSlot, rage::CEcsWorld::kVehicleEcsTag));
	}

	CVehicleWheelManagerComponent* ResolveWheelManager(const rage::CEcsWorld& vehicleEcsWorld,
		const std::uint16_t* slotMap,
		std::uint32_t slotStride) const noexcept
	{
		return static_cast<CVehicleWheelManagerComponent*>(vehicleEcsWorld.ResolveSlotInstance(
			m_EcsEntityId, slotMap, slotStride, kEcsWheelManagerSlot, rage::CEcsWorld::kVehicleEcsTag));
	}

	CVehicleOccupancyComponent* ResolveOccupancy(const rage::fwEcsGroupDescriptor* groupTable) const noexcept
	{
		if (!groupTable)
			return nullptr;

		const auto& group = groupTable[(m_EcsEntityId >> 17) & 0x1Fu];
		return static_cast<CVehicleOccupancyComponent*>(group.ResolveSlot(m_EcsEntityId, group.m_VehicleSeatsSlot));
	}

	CVehicleFlagsComponent* ResolveFlags(const rage::fwEcsGroupDescriptor* groupTable) const noexcept
	{
		if (!groupTable)
			return nullptr;

		const auto& group = groupTable[(m_EcsEntityId >> 17) & 0x1Fu];
		return static_cast<CVehicleFlagsComponent*>(group.ResolveSlot(m_EcsEntityId, group.m_VehicleFlagsSlot));
	}

	CVehicleModelInfo* GetVehicleModelInfo() const noexcept
	{
		return m_DynData ? static_cast<CVehicleModelInfo*>(m_DynData->m_ModelInfo) : nullptr;
	}
};
