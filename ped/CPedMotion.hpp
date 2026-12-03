#pragma once

#include <cstddef>
#include <cstdint>

class CPedMotionComponent
{
public:
	char m_Pad0000[0x149C];            // 0x0000
	std::uint32_t m_GaitState;         // 0x149C ([+0x1490 + 0x0C]: 0/5 sprinting, 3/5 running)
	char m_Pad14A0[0x87C];             // 0x14A0
	float m_MoveRateOverride;          // 0x1D1C
	std::uint8_t m_bHasMoveRateOverride; // 0x1D20
};
static_assert(offsetof(CPedMotionComponent, m_GaitState) == 0x149C);
static_assert(offsetof(CPedMotionComponent, m_MoveRateOverride) == 0x1D1C);
static_assert(offsetof(CPedMotionComponent, m_bHasMoveRateOverride) == 0x1D20);

class CPedRagdollComponent
{
public:
	char m_Pad0000[0x4AC];             // 0x0000
	std::uint32_t m_RagdollState;      // 0x04AC ((m_RagdollState & 0x0F) == 6 -> active ragdoll)

	bool IsRagdoll() const noexcept { return (m_RagdollState & 0x0Fu) == 6u; }
};
static_assert(offsetof(CPedRagdollComponent, m_RagdollState) == 0x4AC);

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
