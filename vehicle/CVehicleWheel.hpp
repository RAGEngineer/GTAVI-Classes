#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>

class CVehicle;

namespace rage
{
	enum eWheelManagerFlags : std::uint32_t
	{
		WMF_NONE              = 0u,
		WMF_ACTIVE            = 1u << 0,
		WMF_BIT_2             = 1u << 2,
		WMF_TYRES_DONT_BURST  = 1u << 5,
		WMF_WHEELS_DONT_BREAK = 1u << 10,
		WMF_BIT_12            = 1u << 12,
		WMF_BIT_13            = 1u << 13
	};

	enum eWheelDynamicFlags : std::uint64_t
	{
		WDF_NONE                   = 0ULL,
		WDF_HEALTH_DIRTY           = 1ULL << 1,
		WDF_BIT_2                  = 1ULL << 2,
		WDF_BIT_7                  = 1ULL << 7,
		WDF_VALID_BONE             = 1ULL << 8,
		WDF_BIT_9                  = 1ULL << 9,
		WDF_DETACHED               = 1ULL << 11,
		WDF_BIT_12                 = 1ULL << 12,
		WDF_BIT_14                 = 1ULL << 14,
		WDF_BIT_15                 = 1ULL << 15,
		WDF_BIT_17                 = 1ULL << 17,
		WDF_BIT_18                 = 1ULL << 18,
		WDF_BIT_20                 = 1ULL << 20,
		WDF_FIXED_MASK_BIT25       = 1ULL << 25,
		WDF_BULLET_ARMOR_OR_IMMUNE = 1ULL << 27,
		WDF_ON_FIRE                = 1ULL << 29,
		WDF_PUNCTURED_OR_DEFORMED  = 1ULL << 32,
		WDF_TYRE_FLAT              = 1ULL << 33,
		WDF_BIT_34                 = 1ULL << 34,
		WDF_BIT_35                 = 1ULL << 35,
		WDF_TYRE_BURST             = 1ULL << 38,
		WDF_FIX_CLEAR_MASK         = (1ULL << 9) | (1ULL << 14) | (1ULL << 15) | (1ULL << 32) | (1ULL << 33) | (1ULL << 38)
	};

	enum eWheelConfigFlags : std::uint64_t
	{
		WCF_NONE               = 0ULL,
		WCF_LEFT_OR_SIDE_BIT1  = 1ULL << 1,
		WCF_BIT_2              = 1ULL << 2,
		WCF_REAR_AXLE          = 1ULL << 3,
		WCF_FRONT_OR_STEER     = 1ULL << 4,
		WCF_BIT_5              = 1ULL << 5,
		WCF_HAS_OPPOSITE_WHEEL = 1ULL << 6,
		WCF_BIT_8              = 1ULL << 8,
		WCF_BIT_9              = 1ULL << 9,
		WCF_BIT_10             = 1ULL << 10,
		WCF_SIZE_DIRTY         = 1ULL << 11,
		WCF_TWO_WHEELER        = 1ULL << 12,
		WCF_BIT_13             = 1ULL << 13,
		WCF_BIT_16             = 1ULL << 16,
		WCF_BULLETPROOF_TYRE   = 1ULL << 17,
		WCF_BIT_18             = 1ULL << 18,
		WCF_TYRE_DAMAGE_FLAG   = 1ULL << 19,
		WCF_ALLOW_DEFORMATION  = 1ULL << 20,
		WCF_BIT_21             = 1ULL << 21,
		WCF_BIT_24             = 1ULL << 24,
		WCF_BIT_26             = 1ULL << 26,
		WCF_NO_OPPOSITE_WHEEL  = 1ULL << 29,
		WCF_BIT_30             = 1ULL << 30
	};

	enum eVehicleWheelHierarchyId : std::int16_t
	{
		VEH_WHEEL_LF  = 0x1E,
		VEH_WHEEL_RF  = 0x1F,
		VEH_WHEEL_LM1 = 0x20,
		VEH_WHEEL_RM1 = 0x21,
		VEH_WHEEL_LR  = 0x22,
		VEH_WHEEL_RR  = 0x23,
		VEH_WHEEL_LM2 = 0x24,
		VEH_WHEEL_RM2 = 0x25,
		VEH_WHEEL_LM3 = 0x26,
		VEH_WHEEL_RM3 = 0x27
	};
}

class CWheelTyreHealth
{
public:
	static constexpr float kDefaultMaxHealth = 1000.0f;
	static constexpr float kFlatHealthThreshold = 350.0f;

	void* m_ModelTyreOwner;            // 0x0000
	float* m_MaxHealthPtr;             // 0x0008
	float m_WearAmount;                // 0x0010

	float GetMaxHealth(float fallback = kDefaultMaxHealth) const noexcept
	{
		if (m_MaxHealthPtr && *m_MaxHealthPtr > 0.0f)
			return *m_MaxHealthPtr;
		return fallback;
	}

	float GetRemainingHealth(float fallbackMax = kDefaultMaxHealth) const noexcept
	{
		return std::max(0.0f, GetMaxHealth(fallbackMax) - m_WearAmount);
	}

	float GetHealthRatio(float fallbackMax = kDefaultMaxHealth) const noexcept
	{
		const float maxHp = GetMaxHealth(fallbackMax);
		if (maxHp <= 0.0f)
			return 0.0f;
		return 1.0f - std::clamp(m_WearAmount / maxHp, 0.0f, 1.0f);
	}

	bool IsBurst() const noexcept { return GetRemainingHealth() <= 0.0f; }
	bool IsFlat() const noexcept { return GetRemainingHealth() <= kFlatHealthThreshold; }
	void ResetWear() noexcept { m_WearAmount = 0.0f; }
};
static_assert(offsetof(CWheelTyreHealth, m_ModelTyreOwner) == 0x00);
static_assert(offsetof(CWheelTyreHealth, m_MaxHealthPtr) == 0x08);
static_assert(offsetof(CWheelTyreHealth, m_WearAmount) == 0x10);

class CWheel
{
public:
	char m_Pad0000[0xA0];                  // 0x0000
	std::uint32_t m_ContactFlags0;         // 0x00A0
	char m_Pad00A4[0x6C];                  // 0x00A4
	void* m_SurfaceData0;                  // 0x0110
	char m_Pad0118[0x108];                 // 0x0118
	std::uint32_t m_ContactFlags1;         // 0x0220
	char m_Pad0224[0x6C];                  // 0x0224
	void* m_SurfaceData1;                  // 0x0290
	char m_Pad0298[0x6E0];                 // 0x0298
	std::uint64_t m_Field0978;             // 0x0978
	void* m_WheelAttachData;               // 0x0980
	char m_Pad0988[0xEC];                  // 0x0988
	std::uint16_t m_Field0A74;             // 0x0A74
	char m_Pad0A76[0x4E];                  // 0x0A76
	float m_Field0AC4;                     // 0x0AC4
	std::uint32_t m_Field0AC8;             // 0x0AC8
	std::uint32_t m_Field0ACC;             // 0x0ACC
	char m_Pad0AD0[0x11C];                 // 0x0AD0
	std::uint32_t m_Field0BEC;             // 0x0BEC
	std::uint32_t m_Field0BF0;             // 0x0BF0
	char m_Pad0BF4[0x55C];                 // 0x0BF4
	std::uint8_t m_Field1150;              // 0x1150
	char m_Pad1151[0x03];                  // 0x1151
	std::uint32_t m_Field1154;             // 0x1154
	char m_Pad1158[0x08];                  // 0x1158
	CVehicle* m_ParentVehicle;             // 0x1160
	void* m_ModelHandlingSubOwner;         // 0x1168
	char m_Pad1170[0x10];                  // 0x1170
	std::uint64_t m_Field1180;             // 0x1180
	void* m_SelfOrComponentPtr;            // 0x1188
	std::uint64_t m_DynamicFlags;          // 0x1190
	std::uint64_t m_ConfigFlags;           // 0x1198
	std::int16_t m_WheelId;                // 0x11A0
	std::uint16_t m_SubWheelTag;           // 0x11A2
	std::uint32_t m_FragComponentId;       // 0x11A4
	std::int16_t m_FragChildren[3];        // 0x11A8
	std::int16_t m_BoneIndex;              // 0x11AE
	std::int16_t m_HubBoneIndex;           // 0x11B0
	std::uint8_t m_TwinWheelIndex;         // 0x11B2
	std::uint8_t m_OppositeWheelIndex;     // 0x11B3
	float m_Field11B4;                     // 0x11B4
	float m_RandomSeedFloat;               // 0x11B8
	char m_Pad11BC[0xC4];                  // 0x11BC
	std::uint32_t m_Field1280;             // 0x1280
	float m_WheelRadius;                   // 0x1284
	float m_WheelWidth;                    // 0x1288
	float m_WheelRimRadius;                // 0x128C
	float m_InitialWheelRadius;            // 0x1290
	float m_InitialWheelWidth;             // 0x1294
	float m_InitialRimRadius;              // 0x1298
	float m_Field129C;                     // 0x129C
	float m_Field12A0;                     // 0x12A0
	float m_Field12A4;                     // 0x12A4
	float m_Field12A8;                     // 0x12A8
	float m_Field12AC;                     // 0x12AC
	std::uint32_t m_Pad12B0;               // 0x12B0
	float m_Field12B4;                     // 0x12B4
	float m_Field12B8;                     // 0x12B8
	char m_Pad12BC[0x10];                  // 0x12BC
	float m_DeformationAmount;             // 0x12CC
	float m_TyreIntegrity;                 // 0x12D0
	char m_Pad12D4[0x14];                  // 0x12D4
	CWheelTyreHealth* m_TyreHealth;        // 0x12E8
	char m_Pad12F0[0x10];                  // 0x12F0
	float m_TyreGripScale0;                // 0x1300
	float m_TyreGripScale1;                // 0x1304
	char m_Pad1308[0x08];                  // 0x1308
	CWheelTyreHealth* m_SuspensionHealth;  // 0x1310
	char m_Pad1318[0xBC];                  // 0x1318
	std::uint32_t m_Field13D4;             // 0x13D4
	std::uint32_t m_Field13D8;             // 0x13D8
	std::uint32_t m_Field13DC;             // 0x13DC

	bool IsBulletproof() const noexcept
	{
		return (m_ConfigFlags & rage::WCF_BULLETPROOF_TYRE) != 0;
	}

	void SetBulletproof(bool enable) noexcept
	{
		if (enable)
			m_ConfigFlags |= rage::WCF_BULLETPROOF_TYRE;
		else
			m_ConfigFlags &= ~rage::WCF_BULLETPROOF_TYRE;
	}

	bool IsTyreBurst() const noexcept
	{
		return (m_DynamicFlags & rage::WDF_TYRE_BURST) != 0 || m_TyreIntegrity <= 0.0f;
	}

	bool IsTyreFlat() const noexcept
	{
		return (m_DynamicFlags & (rage::WDF_TYRE_FLAT | rage::WDF_TYRE_BURST)) != 0 || m_TyreIntegrity <= 0.0f;
	}

	bool IsBrokenOff() const noexcept
	{
		return (m_DynamicFlags & rage::WDF_DETACHED) != 0;
	}

	void ApplyInPlaceTyreFix() noexcept
	{
		m_DynamicFlags = (m_DynamicFlags & ~rage::WDF_FIX_CLEAR_MASK) | rage::WDF_FIXED_MASK_BIT25;
		m_ConfigFlags &= ~rage::WCF_TYRE_DAMAGE_FLAG;
		m_DeformationAmount = 0.0f;
		m_TyreIntegrity = 1.0f;
		m_TyreGripScale0 = 1.0f;
		m_TyreGripScale1 = 0.5f;
		m_Field12AC = 0.0f;
		m_Field13D4 = 0u;
		m_Field13D8 = 0u;
		m_Field13DC = 0u;
	}

	void SetTyreGrip(float gripScale) noexcept
	{
		m_TyreGripScale0 = std::clamp(gripScale, 0.05f, 10.0f);
	}

	bool SetActiveDimensions(float radius, float width, float rimRadius) noexcept
	{
		const float clampedR = std::clamp(radius, 0.05f, 5.0f);
		const float clampedW = std::clamp(width, 0.04f, 4.99f);
		const float clampedRim = std::clamp(rimRadius, 0.04f, 5.0f);
		const bool changed = std::fabs(m_InitialWheelRadius - clampedR) > 1e-4f
			|| std::fabs(m_InitialWheelWidth - clampedW) > 1e-4f
			|| std::fabs(m_InitialRimRadius - clampedRim) > 1e-4f
			|| (m_ConfigFlags & rage::WCF_SIZE_DIRTY) != 0;

		m_InitialWheelRadius = clampedR;
		m_InitialWheelWidth = clampedW;
		m_InitialRimRadius = clampedRim;
		if (changed)
		{
			m_ConfigFlags |= rage::WCF_SIZE_DIRTY;
			m_DynamicFlags |= rage::WDF_FIXED_MASK_BIT25;
		}
		return changed;
	}

	bool ResetActiveDimensions() noexcept
	{
		return SetActiveDimensions(m_WheelRadius, m_WheelWidth, m_WheelRimRadius);
	}
};
static_assert(offsetof(CWheel, m_ContactFlags0) == 0xA0);
static_assert(offsetof(CWheel, m_SurfaceData0) == 0x110);
static_assert(offsetof(CWheel, m_ContactFlags1) == 0x220);
static_assert(offsetof(CWheel, m_SurfaceData1) == 0x290);
static_assert(offsetof(CWheel, m_ParentVehicle) == 0x1160);
static_assert(offsetof(CWheel, m_ModelHandlingSubOwner) == 0x1168);
static_assert(offsetof(CWheel, m_SelfOrComponentPtr) == 0x1188);
static_assert(offsetof(CWheel, m_DynamicFlags) == 0x1190);
static_assert(offsetof(CWheel, m_ConfigFlags) == 0x1198);
static_assert(offsetof(CWheel, m_WheelId) == 0x11A0);
static_assert(offsetof(CWheel, m_FragComponentId) == 0x11A4);
static_assert(offsetof(CWheel, m_FragChildren) == 0x11A8);
static_assert(offsetof(CWheel, m_BoneIndex) == 0x11AE);
static_assert(offsetof(CWheel, m_HubBoneIndex) == 0x11B0);
static_assert(offsetof(CWheel, m_TwinWheelIndex) == 0x11B2);
static_assert(offsetof(CWheel, m_OppositeWheelIndex) == 0x11B3);
static_assert(offsetof(CWheel, m_WheelRadius) == 0x1284);
static_assert(offsetof(CWheel, m_WheelWidth) == 0x1288);
static_assert(offsetof(CWheel, m_WheelRimRadius) == 0x128C);
static_assert(offsetof(CWheel, m_InitialWheelRadius) == 0x1290);
static_assert(offsetof(CWheel, m_InitialWheelWidth) == 0x1294);
static_assert(offsetof(CWheel, m_InitialRimRadius) == 0x1298);
static_assert(offsetof(CWheel, m_DeformationAmount) == 0x12CC);
static_assert(offsetof(CWheel, m_TyreIntegrity) == 0x12D0);
static_assert(offsetof(CWheel, m_TyreHealth) == 0x12E8);
static_assert(offsetof(CWheel, m_TyreGripScale0) == 0x1300);
static_assert(offsetof(CWheel, m_SuspensionHealth) == 0x1310);
static_assert(offsetof(CWheel, m_Field13D4) == 0x13D4);
static_assert(offsetof(CWheel, m_Field13DC) == 0x13DC);

struct CWheelSubNode
{
	char m_Pad0000[0x94];                  // 0x0000
	std::uint8_t m_DirtyFlags;             // 0x0094
};
static_assert(offsetof(CWheelSubNode, m_DirtyFlags) == 0x94);

class CVehicleWheelManagerComponent
{
public:
	static constexpr std::uint32_t kEcsSlotId = 0x32u;
	using FlagChangedFn = void (*)(void* notifyCtx, std::uint32_t flagBitIndex);

	char m_Pad0000[0x08];                  // 0x0000
	std::uintptr_t m_OwnerTagged;          // 0x0008
	std::uint32_t m_Flags;                 // 0x0010
	std::uint32_t m_Pad0014;               // 0x0014
	std::uint64_t m_NotifyContext0;        // 0x0018
	std::uint64_t m_NotifyPad0020;         // 0x0020
	std::uint64_t m_NotifyContext1;        // 0x0028
	FlagChangedFn m_OnFlagChanged;         // 0x0030
	char m_Pad0038[0x2C];                  // 0x0038
	std::int32_t m_SubWheelCount;          // 0x0064
	CWheelSubNode** m_SubWheels;           // 0x0068
	char m_Pad0070[0x20];                  // 0x0070
	std::uint32_t m_WheelCapacity;         // 0x0090
	std::uint32_t m_WheelCount;            // 0x0094
	CWheel** m_Wheels;                     // 0x0098
	union
	{
		CWheel* m_InlineWheels[4];         // 0x00A0
		struct
		{
			std::uint32_t m_WheelStateBits; // 0x00A0
			std::uint32_t m_WheelFlags;     // 0x00A4
		};
	};
	char m_Pad00C0[0x08];                  // 0x00C0
	std::uint8_t m_BoneToSlotMap[0x16];    // 0x00C8

	CVehicle* GetOwnerVehicle() const noexcept
	{
		return reinterpret_cast<CVehicle*>(m_OwnerTagged & ~0xFULL);
	}

	bool HasNotifyDelegate() const noexcept
	{
		return (m_NotifyContext0 | m_NotifyContext1) != 0 && m_OnFlagChanged != nullptr;
	}

	void NotifyFlagChanged(std::uint32_t flagBitIndex) noexcept
	{
		if (HasNotifyDelegate())
			m_OnFlagChanged(&m_NotifyContext0, flagBitIndex);
	}

	bool IsTyresDontBurst() const noexcept
	{
		return (m_Flags & rage::WMF_TYRES_DONT_BURST) != 0;
	}

	bool SetTyresDontBurst(bool enable, bool fireDelegate = true) noexcept
	{
		if (IsTyresDontBurst() == enable)
			return false;

		if (enable)
			m_Flags |= rage::WMF_TYRES_DONT_BURST;
		else
			m_Flags &= ~rage::WMF_TYRES_DONT_BURST;

		if (fireDelegate)
			NotifyFlagChanged(5u);
		return true;
	}

	bool IsWheelsDontBreak() const noexcept
	{
		return (m_Flags & rage::WMF_WHEELS_DONT_BREAK) != 0;
	}

	bool SetWheelsDontBreak(bool enable, bool fireDelegate = true) noexcept
	{
		if (IsWheelsDontBreak() == enable)
			return false;

		if (enable)
			m_Flags |= rage::WMF_WHEELS_DONT_BREAK;
		else
			m_Flags &= ~rage::WMF_WHEELS_DONT_BREAK;

		if (fireDelegate)
			NotifyFlagChanged(10u);
		return true;
	}

	std::uint32_t GetWheelCount() const noexcept { return m_WheelCount; }

	CWheel* GetWheel(std::uint32_t index) const noexcept
	{
		return (m_Wheels && index < m_WheelCount) ? m_Wheels[index] : nullptr;
	}

	CWheel* GetWheelByBoneId(std::uint32_t wheelBoneId) const noexcept
	{
		if (wheelBoneId < 0x1Eu || wheelBoneId >= 0x34u)
			return nullptr;

		const std::uint8_t slot = m_BoneToSlotMap[wheelBoneId - 0x1Eu];
		return (slot != 0xFFu) ? GetWheel(slot) : nullptr;
	}

	void MarkSubWheelsDirty() noexcept
	{
		if (!m_SubWheels || m_SubWheelCount <= 0)
			return;

		for (std::int32_t i = 0; i < m_SubWheelCount; ++i)
		{
			if (CWheelSubNode* sub = m_SubWheels[i])
				sub->m_DirtyFlags |= 0x01u;
		}
	}

	void SetAllWheelsBulletproof(bool enable) noexcept
	{
		if (!m_Wheels)
			return;

		for (std::uint32_t i = 0; i < m_WheelCount; ++i)
		{
			if (CWheel* wheel = m_Wheels[i])
				wheel->SetBulletproof(enable);
		}
	}

	std::uint32_t GetBurstTyreCount() const noexcept
	{
		if (!m_Wheels)
			return 0;

		std::uint32_t burstCount = 0;
		for (std::uint32_t i = 0; i < m_WheelCount; ++i)
		{
			if (const CWheel* wheel = m_Wheels[i])
			{
				if (wheel->IsTyreBurst())
					++burstCount;
			}
		}
		return burstCount;
	}

	bool HasAnyTyreBurst() const noexcept
	{
		return GetBurstTyreCount() > 0;
	}
};
static_assert(offsetof(CVehicleWheelManagerComponent, m_OwnerTagged) == 0x08);
static_assert(offsetof(CVehicleWheelManagerComponent, m_Flags) == 0x10);
static_assert(offsetof(CVehicleWheelManagerComponent, m_NotifyContext0) == 0x18);
static_assert(offsetof(CVehicleWheelManagerComponent, m_NotifyContext1) == 0x28);
static_assert(offsetof(CVehicleWheelManagerComponent, m_OnFlagChanged) == 0x30);
static_assert(offsetof(CVehicleWheelManagerComponent, m_SubWheelCount) == 0x64);
static_assert(offsetof(CVehicleWheelManagerComponent, m_SubWheels) == 0x68);
static_assert(offsetof(CVehicleWheelManagerComponent, m_WheelCapacity) == 0x90);
static_assert(offsetof(CVehicleWheelManagerComponent, m_WheelCount) == 0x94);
static_assert(offsetof(CVehicleWheelManagerComponent, m_Wheels) == 0x98);
static_assert(offsetof(CVehicleWheelManagerComponent, m_InlineWheels) == 0xA0);
static_assert(offsetof(CVehicleWheelManagerComponent, m_WheelStateBits) == 0xA0);
static_assert(offsetof(CVehicleWheelManagerComponent, m_WheelFlags) == 0xA4);
static_assert(offsetof(CVehicleWheelManagerComponent, m_BoneToSlotMap) == 0xC8);
