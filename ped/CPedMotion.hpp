#pragma once

#include <cstddef>
#include <cstdint>

class CPedMotionComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x2Cu;
	static constexpr std::uint8_t kJumpMotionBit = 0x20u;

	char m_Pad0000[0x016E];            // 0x0000
	std::uint8_t m_JumpMotionFlags;    // 0x016E (bit 5 = 0x20)
	char m_Pad016F[0x132D];            // 0x016F
	std::uint32_t m_GaitState;         // 0x149C (4 or 5 = sprinting)
	char m_Pad14A0[0x0730];            // 0x14A0
	std::uint32_t m_MotionState1BD0;   // 0x1BD0
	char m_Pad1BD4[0x0148];            // 0x1BD4
	float m_MoveRateOverride;          // 0x1D1C
	std::uint8_t m_bHasMoveRateOverride; // 0x1D20
	char m_Pad1D21[0x021F];            // 0x1D21
	std::uint32_t m_TaskMotionType;    // 0x1F40

	bool IsSprinting() const noexcept { return m_GaitState == 4u || m_GaitState == 5u; }

	void SetMoveRateOverride(float rate) noexcept
	{
		m_MoveRateOverride = rate;
		m_bHasMoveRateOverride = (rate > 0.0f && rate != 1.0f) ? 1u : 0u;
	}
};
static_assert(offsetof(CPedMotionComponent, m_JumpMotionFlags) == 0x16E);
static_assert(offsetof(CPedMotionComponent, m_GaitState) == 0x149C);
static_assert(offsetof(CPedMotionComponent, m_MotionState1BD0) == 0x1BD0);
static_assert(offsetof(CPedMotionComponent, m_MoveRateOverride) == 0x1D1C);
static_assert(offsetof(CPedMotionComponent, m_bHasMoveRateOverride) == 0x1D20);
static_assert(offsetof(CPedMotionComponent, m_TaskMotionType) == 0x1F40);

class CPedRagdollComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x38u;

	char m_Pad0000[0x08];              // 0x0000
	void* m_OwnerEntity;               // 0x0008
	char m_Pad0010[0x18];              // 0x0010
	void* m_ColliderInst;              // 0x0028
	char m_Pad0030[0x474];             // 0x0030
	float m_RagdollTime;               // 0x04A4
	char m_Pad04A8[0x04];              // 0x04A8
	std::uint32_t m_RagdollState;      // 0x04AC ((m_RagdollState & 0x0F) == 6 -> active ragdoll)

	bool IsRagdoll() const noexcept { return (m_RagdollState & 0x0Fu) == 6u; }
};
static_assert(offsetof(CPedRagdollComponent, m_OwnerEntity) == 0x08);
static_assert(offsetof(CPedRagdollComponent, m_ColliderInst) == 0x28);
static_assert(offsetof(CPedRagdollComponent, m_RagdollTime) == 0x4A4);
static_assert(offsetof(CPedRagdollComponent, m_RagdollState) == 0x4AC);

class CPedRagdollBlockingComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x06u;

	char m_Pad0000[0x08];                    // 0x0000
	std::uintptr_t m_OwnerPedTagged;         // 0x0008
	char m_Pad0010[0x200];                   // 0x0010
	std::uint32_t m_RagdollBlockingFlags;    // 0x0210
};
static_assert(offsetof(CPedRagdollBlockingComponent, m_OwnerPedTagged) == 0x08);
static_assert(offsetof(CPedRagdollBlockingComponent, m_RagdollBlockingFlags) == 0x210);

class CPedPhysicsComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x32u;
	static constexpr std::uint32_t kPhysSwimming = (1u << 6);
	static constexpr std::uint32_t kPhysNoCollision = (1u << 21);
	static constexpr std::uint32_t kPhysFreezeCollision = (1u << 22);
	static constexpr std::uint32_t kPhysNoGravity = (1u << 28);

	char m_Pad0000[0x08];              // 0x0000
	void* m_PhysicsColliderSubData;    // 0x0008
	char m_Pad0010[0x210];             // 0x0010
	std::uint32_t m_Flags220;          // 0x0220
	char m_Pad0224[0x10];              // 0x0224
	std::uint32_t m_PhysicsFlags;      // 0x0234

	bool IsSwimmingFlagSet() const noexcept { return (m_PhysicsFlags & kPhysSwimming) != 0; }
	bool HasNoCollision() const noexcept { return (m_PhysicsFlags & kPhysNoCollision) != 0; }
	bool HasNoGravity() const noexcept { return (m_PhysicsFlags & kPhysNoGravity) != 0; }

	void SetNoCollision(bool disableCollision) noexcept
	{
		if (disableCollision)
			m_PhysicsFlags |= kPhysNoCollision;
		else
			m_PhysicsFlags &= ~kPhysNoCollision;
	}

	void SetNoGravity(bool disableGravity) noexcept
	{
		if (disableGravity)
			m_PhysicsFlags |= kPhysNoGravity;
		else
			m_PhysicsFlags &= ~kPhysNoGravity;
	}
};
static_assert(offsetof(CPedPhysicsComponent, m_PhysicsColliderSubData) == 0x08);
static_assert(offsetof(CPedPhysicsComponent, m_Flags220) == 0x220);
static_assert(offsetof(CPedPhysicsComponent, m_PhysicsFlags) == 0x234);

class CPedSwimmingComponent
{
public:
	char m_Pad0000[0x44];              // 0x0000
	float m_SwimFactor;                // 0x0044 (== 1.0f when fully swimming)

	bool IsSwimming() const noexcept { return m_SwimFactor == 1.0f; }
};
static_assert(offsetof(CPedSwimmingComponent, m_SwimFactor) == 0x44);

class CPedDuckComponent
{
public:
	char m_Pad0000[0x08];              // 0x0000
	void* m_DuckController;            // 0x0008
	char m_Pad0010[0x230];             // 0x0010
	void* m_StanceData;                // 0x0240
};
static_assert(offsetof(CPedDuckComponent, m_DuckController) == 0x08);
static_assert(offsetof(CPedDuckComponent, m_StanceData) == 0x240);
