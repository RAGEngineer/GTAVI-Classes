#pragma once

#include <bit>
#include <cstddef>
#include <cstdint>

struct CPedHealthEntry
{
	std::uint32_t m_TypeOrId;          // 0x0000
	std::uint32_t m_EncHealthLo;       // 0x0004 (paired with m_EncHealthHi)
	std::uint32_t m_EncHealthHi;       // 0x0008
	std::uint32_t m_EncBaseMaxLo;      // 0x000C (paired with m_EncBaseMaxHi)
	std::uint32_t m_EncBaseMaxHi;      // 0x0010
	std::uint32_t m_EncClampLo;        // 0x0014 (paired with m_EncClampHi)
	std::uint32_t m_EncClampHi;        // 0x0018
	std::uint32_t m_EncMultLo;         // 0x001C (paired with m_EncMultHi)
	std::uint32_t m_EncMultHi;         // 0x0020
	char m_Pad0024[0x1A];              // 0x0024
	std::uint8_t m_EncFlagsLo;         // 0x003E
	std::uint8_t m_EncFlagsHi;         // 0x003F
	char m_Pad0040[0x04];              // 0x0040

	static float BitsToFloat(std::uint32_t bits) noexcept
	{
		return std::bit_cast<float>(bits);
	}

	static std::uint32_t FloatToBits(float v) noexcept
	{
		return std::bit_cast<std::uint32_t>(v);
	}

	std::uint8_t GetDecodedFlags() const noexcept
	{
		const std::uint8_t key = std::rotl(m_EncFlagsHi, 1);
		const std::uint8_t x = static_cast<std::uint8_t>(m_EncFlagsLo ^ key);
		return std::rotl(x, static_cast<int>((key & 3u) + 1u));
	}

	float GetCurrentHealth() const noexcept
	{
		const std::uint32_t k = std::rotr(m_EncHealthHi, 0x12);
		const std::uint32_t rot = (k & 0x0Fu) + 2u;
		const std::uint32_t d = ~std::rotl(std::rotr(m_EncHealthLo ^ k, 0x10), static_cast<int>(rot));
		return BitsToFloat(d);
	}

	void SetCurrentHealth(float value) noexcept
	{
		const std::uint32_t k = std::rotr(m_EncHealthHi, 0x12);
		const std::uint32_t nib = k & 0x0Fu;
		const std::uint32_t r1 = nib + 2u;
		const std::uint32_t r2 = 0x1Eu - nib;
		const std::uint32_t inv = ~FloatToBits(value);
		const std::uint32_t s = std::rotr(inv, 0x10);
		const std::uint32_t unrot = (s >> r1) | (s << r2);
		m_EncHealthLo = unrot ^ k;
	}

	float GetBaseMaxHealth() const noexcept
	{
		const std::uint32_t k = std::rotr(m_EncBaseMaxHi, 0x12);
		const std::uint32_t rot = (k & 0x0Fu) + 3u;
		const std::uint32_t s = std::rotl(m_EncBaseMaxLo ^ k, static_cast<int>(rot));
		return BitsToFloat(~std::rotr(s, 0x10));
	}

	void SetBaseMaxHealth(float value) noexcept
	{
		const std::uint32_t k = std::rotr(m_EncBaseMaxHi, 0x12);
		const std::uint32_t rot = (k & 0x0Fu) + 3u;
		const std::uint32_t s = std::rotr(~FloatToBits(value), 0x10);
		m_EncBaseMaxLo = std::rotr(s, static_cast<int>(rot)) ^ k;
	}

	float GetMaxHealthMultiplier() const noexcept
	{
		const std::uint32_t k = std::rotr(m_EncMultHi, 0x11);
		const std::uint32_t rot = (k & 0x0Fu) + 5u;
		const std::uint32_t s = std::rotl(m_EncMultLo ^ k, static_cast<int>(rot));
		return BitsToFloat(~std::rotr(s, 0x10));
	}

	float GetClampCap() const noexcept
	{
		const std::uint32_t k = std::rotr(m_EncClampHi, 0x11);
		const std::uint32_t rot = (k & 0x0Fu) + 4u;
		const std::uint32_t s = std::rotl(std::rotr(m_EncClampLo ^ k, 0x10), static_cast<int>(rot));
		return BitsToFloat(~s);
	}

	float GetEffectiveMaxHealth() const noexcept
	{
		const float baseMult = GetBaseMaxHealth() * GetMaxHealthMultiplier();
		if ((GetDecodedFlags() & 0x10u) != 0u)
			return baseMult;
		const float cap = GetClampCap();
		return baseMult < cap ? baseMult : cap;
	}
};
static_assert(sizeof(CPedHealthEntry) == 0x44);

class CPedHealthData
{
public:
	char m_Pad0000[0x04];              // 0x0000
	std::int32_t m_EntryCount;         // 0x0004
	CPedHealthEntry* m_Entries;        // 0x0008 (stride 0x44)
	char m_Pad0010[0x24];              // 0x0010
	float m_MaxHealthCoeff;            // 0x0034
	float m_MaxHealth;                 // 0x0038
	float m_UnclampedMaxHealth;        // 0x003C
	float m_Health;                    // 0x0040
	std::uint8_t m_IsAlive;            // 0x0044
	char m_Pad0045[0x279];             // 0x0045
	std::uint16_t m_HealthStateIndex;  // 0x02BE

	float GetTotalEntryHealth() const noexcept
	{
		if (!m_Entries || m_EntryCount <= 0)
			return m_Health;

		float total = 0.0f;
		for (std::int32_t i = 0; i < m_EntryCount; ++i)
			total += m_Entries[i].GetCurrentHealth();
		return total;
	}

	void SetHealth(float newHealth) noexcept
	{
		if (m_Entries && m_EntryCount > 0)
		{
			const float max0 = m_Entries[0].GetEffectiveMaxHealth();
			const float clamped = (max0 > 0.0f && newHealth > max0) ? max0 : newHealth;
			m_Entries[0].SetCurrentHealth(clamped);
			m_Health = GetTotalEntryHealth();
			m_IsAlive = (m_Health > 0.0f) ? 1u : 0u;
			return;
		}
		m_Health = newHealth;
		m_IsAlive = (newHealth > 0.0f) ? 1u : 0u;
	}

	void SetMaxHealth(float newMaxHealth) noexcept
	{
		if (newMaxHealth <= 0.0f)
			return;
		if (m_Entries && m_EntryCount > 0)
		{
			m_Entries[0].SetBaseMaxHealth(newMaxHealth);
			m_MaxHealth = m_Entries[0].GetEffectiveMaxHealth();
			m_MaxHealthCoeff = newMaxHealth;
			m_UnclampedMaxHealth = m_MaxHealth;
		}
		else
		{
			m_MaxHealth = newMaxHealth;
		}
	}
};
static_assert(offsetof(CPedHealthData, m_EntryCount) == 0x04);
static_assert(offsetof(CPedHealthData, m_Entries) == 0x08);
static_assert(offsetof(CPedHealthData, m_MaxHealthCoeff) == 0x34);
static_assert(offsetof(CPedHealthData, m_MaxHealth) == 0x38);
static_assert(offsetof(CPedHealthData, m_UnclampedMaxHealth) == 0x3C);
static_assert(offsetof(CPedHealthData, m_Health) == 0x40);
static_assert(offsetof(CPedHealthData, m_IsAlive) == 0x44);
static_assert(offsetof(CPedHealthData, m_HealthStateIndex) == 0x2BE);

class CPedHealthSubHolder
{
public:
	char m_Pad0000[0x1C];                 // 0x0000
	float m_MaxTimeUnderwater;            // 0x001C (SET_PED_MAX_TIME_UNDERWATER)
	char m_Pad0020[0x48];                 // 0x0020
	CPedHealthData* m_HealthData;         // 0x0068
	char m_Pad0070[0x0C];                 // 0x0070
	float m_HealthRechargeMultiplier;     // 0x007C
	char m_Pad0080[0x09];                 // 0x0080
	std::uint8_t m_bCanTakeDamage;        // 0x0089
	char m_Pad008A[0x26];                 // 0x008A
	std::uint32_t m_MinDamageState;       // 0x00B0
	std::uint32_t m_DamageState;          // 0x00B4 (1 = invincible, 6 = normal)
	char m_Pad00B8[0x6C];                 // 0x00B8
	std::uint8_t m_bHealthDamageEnabled;  // 0x0124
	char m_Pad0125[0xBFB];                // 0x0125
	void* m_VehicleOrMount;               // 0x0D20
};
static_assert(offsetof(CPedHealthSubHolder, m_MaxTimeUnderwater) == 0x1C);
static_assert(offsetof(CPedHealthSubHolder, m_HealthData) == 0x68);
static_assert(offsetof(CPedHealthSubHolder, m_HealthRechargeMultiplier) == 0x7C);
static_assert(offsetof(CPedHealthSubHolder, m_bCanTakeDamage) == 0x89);
static_assert(offsetof(CPedHealthSubHolder, m_MinDamageState) == 0xB0);
static_assert(offsetof(CPedHealthSubHolder, m_DamageState) == 0xB4);
static_assert(offsetof(CPedHealthSubHolder, m_bHealthDamageEnabled) == 0x124);
static_assert(offsetof(CPedHealthSubHolder, m_VehicleOrMount) == 0xD20);

class CPedHealthHolder
{
public:
	static constexpr std::uint32_t kHolderFlagInvincible = (1u << 25); // 0x02000000

	char m_Pad0000[0x14];              // 0x0000
	std::uint32_t m_HolderFlags;       // 0x0014 (bit 25 = player invincible)
	char m_Pad0018[0x08];              // 0x0018
	CPedHealthSubHolder* m_SubHolder;  // 0x0020

	void SetInvincibleFlags(bool invincible) noexcept
	{
		if (invincible)
			m_HolderFlags |= kHolderFlagInvincible;
		else
			m_HolderFlags &= ~kHolderFlagInvincible;

		if (m_SubHolder)
		{
			if (m_SubHolder->m_MinDamageState <= (invincible ? 1u : 6u))
				m_SubHolder->m_DamageState = invincible ? 1u : 6u;
			m_SubHolder->m_bCanTakeDamage = invincible ? 0u : 1u;
			m_SubHolder->m_bHealthDamageEnabled = invincible ? 0u : 1u;
		}
	}
};
static_assert(offsetof(CPedHealthHolder, m_HolderFlags) == 0x14);
static_assert(offsetof(CPedHealthHolder, m_SubHolder) == 0x20);

class CProofsComponent
{
public:
	static constexpr std::uint32_t kProofBullet = (1u << 0);          // 0x0001
	static constexpr std::uint32_t kProofFire = (1u << 1);            // 0x0002
	static constexpr std::uint32_t kProofCollision = (1u << 2);       // 0x0004
	static constexpr std::uint32_t kProofMelee = (1u << 3);           // 0x0008
	static constexpr std::uint32_t kProofInvincible = (1u << 4);      // 0x0010 (SET_ENTITY_INVINCIBLE / !_GET_ENTITY_CAN_BE_DAMAGED)
	static constexpr std::uint32_t kProofExplosion = (1u << 6);       // 0x0040
	static constexpr std::uint32_t kProofSteam = (1u << 8);           // 0x0100
	static constexpr std::uint32_t kProofWater = (1u << 9);           // 0x0200
	static constexpr std::uint32_t kProofDrowning = (1u << 10);       // 0x0400
	static constexpr std::uint32_t kProofSmokeOrSpecial = (1u << 11); // 0x0800
	static constexpr std::uint32_t kAllGodmodeProofs =
		kProofBullet | kProofFire | kProofCollision | kProofMelee | kProofInvincible |
		kProofExplosion | kProofSteam | kProofWater | kProofDrowning | kProofSmokeOrSpecial;

	char m_Pad0000[0x10];              // 0x0000
	std::uint32_t m_ProofFlags;        // 0x0010

	bool HasProof(std::uint32_t mask) const noexcept { return (m_ProofFlags & mask) == mask; }
	bool IsInvincible() const noexcept { return (m_ProofFlags & kProofInvincible) != 0u; }

	void SetProof(std::uint32_t mask, bool enable) noexcept
	{
		if (enable)
			m_ProofFlags |= mask;
		else
			m_ProofFlags &= ~mask;
	}

	void SetInvincible(bool enable) noexcept { SetProof(kProofInvincible, enable); }
	void SetAllProofs(bool enable) noexcept { SetProof(kAllGodmodeProofs, enable); }
};
static_assert(offsetof(CProofsComponent, m_ProofFlags) == 0x10);

class CPedStaminaValues
{
public:
	char m_Pad0000[0x38];              // 0x0000
	float m_MaxStamina;                // 0x0038
	float m_StaminaDivisor;            // 0x003C
	float m_Stamina;                   // 0x0040
};
static_assert(offsetof(CPedStaminaValues, m_MaxStamina) == 0x38);
static_assert(offsetof(CPedStaminaValues, m_StaminaDivisor) == 0x3C);
static_assert(offsetof(CPedStaminaValues, m_Stamina) == 0x40);

class CPedStaminaComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x44u;

	char m_Pad0000[0x08];              // 0x0000
	std::uintptr_t m_OwnerPedTagged;   // 0x0008 (mask & ~0xF -> CPed*)
	char m_Pad0010[0x08];              // 0x0010
	CPedStaminaValues m_Values;        // 0x0018 (m_MaxStamina at +0x50, m_Stamina at +0x58)
	char m_Pad005C[0x14];              // 0x005C
	float m_RegenThreshold;            // 0x0070
	std::uint32_t m_Pad0074;           // 0x0074
	std::uint8_t m_DepletedFlag;       // 0x0078
	char m_Pad0079[0x1F];              // 0x0079
	float m_SpentAccumulator;          // 0x0098

	void RestoreFull() noexcept
	{
		m_Values.m_Stamina = m_Values.m_MaxStamina;
		m_DepletedFlag = 0u;
		m_SpentAccumulator = 0.0f;
	}
};
static_assert(offsetof(CPedStaminaComponent, m_OwnerPedTagged) == 0x08);
static_assert(offsetof(CPedStaminaComponent, m_Values) + offsetof(CPedStaminaValues, m_MaxStamina) == 0x50);
static_assert(offsetof(CPedStaminaComponent, m_Values) + offsetof(CPedStaminaValues, m_Stamina) == 0x58);
static_assert(offsetof(CPedStaminaComponent, m_DepletedFlag) == 0x78);
static_assert(offsetof(CPedStaminaComponent, m_SpentAccumulator) == 0x98);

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
	static constexpr std::uint32_t kEcsSlotId = 0x40u;
	static constexpr std::uint32_t kMaxFlagIndex = 0x45Bu;
	static constexpr std::uint32_t kWordCount = 35u;

	static constexpr std::uint32_t kFlagCantRagdollFromPlayerImpact = 194u; // +0x28 bit 2
	static constexpr std::uint32_t kFlagInvincible = 463u;                  // 0x1CF
	static constexpr std::uint32_t kFlagPlayerIgnoreWorldSlot8 = 750u;      // +0x6C bit 14

	char m_Pad0000[0x10];                      // 0x0000
	std::uint32_t m_PrimaryFlags[kWordCount];  // 0x0010
	std::uint32_t m_OverrideFlags[kWordCount]; // 0x009C
	char m_Pad0128[0xF0];                      // 0x0128
	std::uint8_t m_DirtyFlags218;              // 0x0218 (bit 0 set on modification)

	bool GetConfigFlag(std::uint32_t flagId) const noexcept
	{
		if (flagId > kMaxFlagIndex)
			return false;

		const std::uint32_t word = flagId >> 5;
		const std::uint32_t mask = 1u << (flagId & 31u);
		return ((m_PrimaryFlags[word] | m_OverrideFlags[word]) & mask) != 0;
	}

	void SetConfigFlag(std::uint32_t flagId, bool value) noexcept
	{
		if (flagId > kMaxFlagIndex)
			return;

		const std::uint32_t word = flagId >> 5;
		const std::uint32_t mask = 1u << (flagId & 31u);
		if (value)
			m_PrimaryFlags[word] |= mask;
		else
			m_PrimaryFlags[word] &= ~mask;
		m_DirtyFlags218 |= 0x01u;
	}
};
static_assert(offsetof(CPedConfigFlags, m_PrimaryFlags) == 0x10);
static_assert(offsetof(CPedConfigFlags, m_OverrideFlags) == 0x9C);
static_assert(offsetof(CPedConfigFlags, m_DirtyFlags218) == 0x218);
