#pragma once

#include <cstddef>
#include <cstdint>

class CPedHealthData
{
public:
	char m_Pad0000[0x38];              // 0x0000
	float m_MaxHealth;                 // 0x0038
	char m_Pad003C[0x04];              // 0x003C
	float m_Health;                    // 0x0040
	char m_Pad0044[0x27A];             // 0x0044
	std::uint16_t m_HealthStateIndex;  // 0x02BE
};
static_assert(offsetof(CPedHealthData, m_MaxHealth) == 0x38);
static_assert(offsetof(CPedHealthData, m_Health) == 0x40);
static_assert(offsetof(CPedHealthData, m_HealthStateIndex) == 0x2BE);

class CPedHealthSubHolder
{
public:
	char m_Pad0000[0x68];              // 0x0000
	CPedHealthData* m_HealthData;      // 0x0068
};
static_assert(offsetof(CPedHealthSubHolder, m_HealthData) == 0x68);

class CPedHealthHolder
{
public:
	char m_Pad0000[0x10];              // 0x0000
	CPedHealthData* m_HealthData;      // 0x0010
	char m_Pad0018[0x08];              // 0x0018
	CPedHealthSubHolder* m_SubHolder;  // 0x0020
};
static_assert(offsetof(CPedHealthHolder, m_HealthData) == 0x10);
static_assert(offsetof(CPedHealthHolder, m_SubHolder) == 0x20);

class CPedStaminaValues
{
public:
	char m_Pad0000[0x38];              // 0x0000
	float m_MaxStamina;                // 0x0038
	char m_Pad003C[0x04];              // 0x003C
	float m_Stamina;                   // 0x0040
};
static_assert(offsetof(CPedStaminaValues, m_MaxStamina) == 0x38);
static_assert(offsetof(CPedStaminaValues, m_Stamina) == 0x40);

class CPedStaminaComponent
{
public:
	char m_Pad0000[0x18];              // 0x0000
	CPedStaminaValues m_Values;        // 0x0018 (m_MaxStamina at +0x50, m_Stamina at +0x58)
};
static_assert(offsetof(CPedStaminaComponent, m_Values) + offsetof(CPedStaminaValues, m_MaxStamina) == 0x50);
static_assert(offsetof(CPedStaminaComponent, m_Values) + offsetof(CPedStaminaValues, m_Stamina) == 0x58);

class CPedProofEntry
{
public:
	static constexpr std::uint32_t kProofEntityInvincible = 0x48391B87u;
	static constexpr std::uint32_t kProofPedInvincible = 0x4839F0C7u;

	char m_Pad0000[0x10];              // 0x0000
	std::uint32_t m_ProofFlags;        // 0x0010
	char m_Pad0014[0x16FC];            // 0x0014
};
static_assert(offsetof(CPedProofEntry, m_ProofFlags) == 0x10);
static_assert(sizeof(CPedProofEntry) == 0x1710);

class CPedProofRegistry
{
public:
	char m_Pad0000[0x148];             // 0x0000
	std::uint32_t m_Count;             // 0x0148
	std::uint32_t m_Pad014C;           // 0x014C
	CPedProofEntry* m_Entries;         // 0x0150
};
static_assert(offsetof(CPedProofRegistry, m_Count) == 0x148);
static_assert(offsetof(CPedProofRegistry, m_Entries) == 0x150);

class CPedConfigFlags
{
public:
	static constexpr std::uint32_t kMaxFlagIndex = 0x45Bu;
	static constexpr std::uint32_t kWordCount = 35u;

	char m_Pad0000[0x10];                      // 0x0000
	std::uint32_t m_PrimaryFlags[kWordCount];  // 0x0010
	std::uint32_t m_OverrideFlags[kWordCount]; // 0x009C

	bool GetConfigFlag(std::uint32_t flagId) const noexcept
	{
		if (flagId > kMaxFlagIndex)
			return false;

		const std::uint32_t word = flagId >> 5;
		const std::uint32_t mask = 1u << (flagId & 31u);
		return ((m_PrimaryFlags[word] | m_OverrideFlags[word]) & mask) != 0;
	}
};
static_assert(offsetof(CPedConfigFlags, m_PrimaryFlags) == 0x10);
static_assert(offsetof(CPedConfigFlags, m_OverrideFlags) == 0x9C);
