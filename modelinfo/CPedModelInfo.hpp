#pragma once

#include "CBaseModelInfo.hpp"
#include "../rage/atString.hpp"
#include <cstddef>
#include <cstdint>

class alignas(16) CPedModelInfo : public CBaseModelInfo
{
public:
	rage::atArray<std::uint32_t> m_Array00C0;       // 0x00C0
	rage::atArray<std::uint32_t> m_Array00D0;       // 0x00D0
	std::uint32_t m_Field00E0;                      // 0x00E0
	std::uint32_t m_FullBodyDamageClipSetHash;      // 0x00E4
	std::uint32_t m_AdditiveDamageClipSetHash;      // 0x00E8
	std::uint32_t m_ClipSet00EC;                    // 0x00EC
	std::uint32_t m_ClipSet00F0;                    // 0x00F0
	std::uint32_t m_ClipSet00F4;                    // 0x00F4
	std::uint32_t m_Field00F8;                      // 0x00F8
	std::uint32_t m_Field00FC;                      // 0x00FC
	std::uint32_t m_ClipSet0100;                    // 0x0100
	std::uint32_t m_ClipSet0104;                    // 0x0104
	std::uint32_t m_Field0108;                      // 0x0108
	std::uint32_t m_PropsNameHash;                  // 0x010C
	char m_Pad0110[0x14];                           // 0x0110
	std::uint32_t m_VisemeClipSetHash;              // 0x0124
	std::uint32_t m_FacialClipsetGroupHash;         // 0x0128
	std::uint32_t m_Field012C;                      // 0x012C
	char m_Pad0130[0x10];                           // 0x0130
	std::uint32_t m_DefaultWeaponLoadoutHash;       // 0x0140
	std::uint32_t m_Field0144;                      // 0x0144
	std::uint32_t m_Field0148;                      // 0x0148
	std::uint32_t m_Field014C;                      // 0x014C
	std::uint32_t m_Field0150;                      // 0x0150
	float m_MinActivationImpulse;                   // 0x0154
	char m_Pad0158[0x10];                           // 0x0158
	std::uint64_t m_AffluenceGroup;                 // 0x0168
	std::uint32_t m_PersonalityHash;                // 0x0170
	std::uint32_t m_Field0174;                      // 0x0174
	std::int32_t m_Field0178;                       // 0x0178 (-1 default)
	std::uint32_t m_PedVoiceGroupHash;              // 0x017C
	std::uint64_t m_Field0180;                      // 0x0180
	std::uint32_t m_AnimalAudioHash;                // 0x0188
	std::uint32_t m_Field018C;                      // 0x018C
	std::uint32_t m_Field0190;                      // 0x0190
	std::uint32_t m_Field0194;                      // 0x0194
	std::uint32_t m_Field0198;                      // 0x0198
	std::uint32_t m_SexinessFlags;                  // 0x019C
	std::uint16_t m_Field01A0;                      // 0x01A0 (0xFFFF default)
	std::uint16_t m_Pad01A2;                        // 0x01A2
	std::uint32_t m_Field01A4;                      // 0x01A4
	std::uint64_t m_DefaultSpawningPref;            // 0x01A8
	std::uint32_t m_Field01B0;                      // 0x01B0
	std::uint32_t m_Pad01B4;                        // 0x01B4
	void* m_PedVariationData;                       // 0x01B8 (0x860 struct)
	void* m_Ptr01C0;                                // 0x01C0
	std::uint32_t m_Field01C8;                      // 0x01C8
	float m_Scale;                                  // 0x01CC
	float m_Field01D0;                              // 0x01D0
	std::uint32_t m_Field01D4;                      // 0x01D4
	void* m_Ptr01D8;                                // 0x01D8
	float m_Field01E0[2];                           // 0x01E0
	void* m_Ptr01E8;                                // 0x01E8
	std::uint16_t m_Field01F0;                      // 0x01F0
	std::uint16_t m_Count01F2;                      // 0x01F2
	std::uint32_t m_Pad01F4;                        // 0x01F4
	float m_KilledPerceptionRangeMod;               // 0x01F8
	std::uint32_t m_Field01FC;                      // 0x01FC
	float m_Field0200;                              // 0x0200
	std::uint32_t m_Field0204;                      // 0x0204
	std::uint32_t m_Field0208;                      // 0x0208
	std::uint32_t m_Field020C;                      // 0x020C
	void* m_Ptr0210;                                // 0x0210 (0x10 struct)
	std::uint32_t m_PedProfileHash;                 // 0x0218
	std::uint32_t m_NameHash021C;                   // 0x021C
	std::uint64_t m_HashKey0220;                    // 0x0220
	std::uint32_t m_Hash0228;                       // 0x0228
	std::uint32_t m_Hash022C;                       // 0x022C
	std::uint32_t m_Hash0230;                       // 0x0230
	std::uint32_t m_Hash0234;                       // 0x0234
	std::uint32_t m_Hash0238;                       // 0x0238
	std::uint32_t m_Hash023C;                       // 0x023C
	std::uint32_t m_Hash0240;                       // 0x0240
	std::uint32_t m_Hash0244;                       // 0x0244
	std::uint32_t m_Hash0248;                       // 0x0248
	std::uint32_t m_Hash024C;                       // 0x024C
	std::uint32_t m_Hash0250;                       // 0x0250
	std::uint32_t m_Hash0254;                       // 0x0254
	std::uint32_t m_Hash0258;                       // 0x0258
	std::uint32_t m_Hash025C;                       // 0x025C
	std::uint32_t m_Hash0260;                       // 0x0260
	std::uint32_t m_SpeciesHash;                    // 0x0264 (0 or 0xF6A70676 = human)
	std::uint32_t m_Hash0268;                       // 0x0268
	std::uint32_t m_Hash026C;                       // 0x026C
	std::uint32_t m_Hash0270;                       // 0x0270
	std::uint32_t m_Hash0274;                       // 0x0274
	std::uint32_t m_Hash0278;                       // 0x0278
	std::uint32_t m_Hash027C;                       // 0x027C
	void* m_Ptr0280;                                // 0x0280 (0x0C struct)
	std::uint32_t m_VfxInfoNameHash;                // 0x0288
	std::uint32_t m_Flags028C;                      // 0x028C (bit 1)
	std::uint32_t m_SuperlodTypeHash;               // 0x0290
	std::uint8_t m_Flags0294;                       // 0x0294
	std::uint8_t m_Flags0295;                       // 0x0295
	std::uint8_t m_Flags0296;                       // 0x0296
	char m_Pad0297[0x09];                           // 0x0297

	bool IsHuman() const noexcept
	{
		return m_SpeciesHash == 0u || m_SpeciesHash == 0xF6A70676u;
	}
};
static_assert(sizeof(CPedModelInfo) == 0x2A0);
static_assert(offsetof(CPedModelInfo, m_PedVariationData) == 0x1B8);
static_assert(offsetof(CPedModelInfo, m_Scale) == 0x1CC);
static_assert(offsetof(CPedModelInfo, m_SpeciesHash) == 0x264);
static_assert(offsetof(CPedModelInfo, m_SuperlodTypeHash) == 0x290);
