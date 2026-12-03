#pragma once

#include "../rage/fwBasePool.hpp"
#include "fwEntity.hpp"
#include <cstddef>
#include <cstdint>

namespace rage
{
	struct fwGuid
	{
		std::uint64_t m_Low;  // 0x0000
		std::uint64_t m_High; // 0x0008
	};
	static_assert(sizeof(fwGuid) == 0x10);

	struct fwPackedEntityHandle
	{
		static constexpr std::uint32_t kIndexMask = 0x0001FFFFu;
		static constexpr std::uint32_t kInvalidIndex = 0x0001FFFFu;
		static constexpr std::uint32_t kPoolTypeShift = 17u;
		static constexpr std::uint32_t kPoolTypeMask = 0x0000001Fu;
		static constexpr std::uint32_t kGenerationShift = 22u;
		static constexpr std::uint32_t kGenerationMask = 0xFFC00000u;

		static constexpr std::uint32_t GetIndex(std::uint32_t handle) noexcept
		{
			return handle & kIndexMask;
		}

		static constexpr std::uint32_t GetPoolType(std::uint32_t handle) noexcept
		{
			return (handle >> kPoolTypeShift) & kPoolTypeMask;
		}

		static constexpr std::uint32_t GetGeneration(std::uint32_t handle) noexcept
		{
			return handle >> kGenerationShift;
		}

		static constexpr std::uint32_t Encode(std::uint32_t slotIndex, std::uint8_t poolType, std::uint32_t slotFlags) noexcept
		{
			return ((slotFlags << 5) & kGenerationMask)
				| ((static_cast<std::uint32_t>(poolType) & kPoolTypeMask) << kPoolTypeShift)
				| (slotIndex & kIndexMask);
		}
	};

	struct fwEntityPoolTable
	{
		fwEntityHandlePool* m_Pools[32]; // indexed by m_EntityType & 0x1F

		fwEntityHandlePool* GetPool(std::uint8_t entityType) const noexcept
		{
			return m_Pools[entityType & 0x1Fu];
		}

		static bool TryGetSlotIndex(const fwEntityHandlePool* pool, const void* entity, std::uint32_t& outIndex) noexcept
		{
			if (!pool || !pool->m_Entries || !pool->m_ItemSize || !entity)
				return false;

			const auto addr = reinterpret_cast<std::uintptr_t>(entity);
			if (addr < pool->m_Entries)
				return false;

			const std::uintptr_t delta = addr - pool->m_Entries;
			if ((delta % pool->m_ItemSize) != 0)
				return false;

			const std::uint32_t idx = static_cast<std::uint32_t>(delta / pool->m_ItemSize);
			if (idx >= fwPackedEntityHandle::kInvalidIndex)
				return false;

			outIndex = idx;
			return true;
		}

		void* ResolveHandle(std::uint32_t handle) const noexcept
		{
			const std::uint32_t idx = fwPackedEntityHandle::GetIndex(handle);
			if (idx == fwPackedEntityHandle::kInvalidIndex)
				return nullptr;

			const fwEntityHandlePool* pool = m_Pools[fwPackedEntityHandle::GetPoolType(handle)];
			if (!pool || !pool->m_Entries || !pool->m_Flags || !pool->m_ItemSize)
				return nullptr;

			const std::uint32_t flags = pool->m_Flags[idx];
			const std::uint32_t slotGen = (flags >> 17) & 0x3FFu; // bextr(..., 0x0A11)
			if (slotGen != fwPackedEntityHandle::GetGeneration(handle))
				return nullptr;

			if ((flags & pool->m_FlagMask) != pool->m_FlagMask)
				return nullptr;

			return reinterpret_cast<void*>(pool->m_Entries + static_cast<std::uintptr_t>(idx) * pool->m_ItemSize);
		}
	};

	namespace fwEntityGlobals
	{
		inline constexpr std::uint32_t kEntityPoolTableRva = 0xABBE7C0u;        // fwEntityPoolTable
		inline constexpr std::uint32_t kPedHandlePoolRva = 0xABB6918u;          // fwEntityHandlePool* for Ped handles
		inline constexpr std::uint32_t kNetEntityPoolRva = 0xAB56668u;          // fwEntityHandlePool* for synced entity wrappers
		inline constexpr std::uint32_t kGuidRegistryLockRva = 0x7445E50u;      // spinlock dword (+0x08 waiter)
		inline constexpr std::uint32_t kResolveGuidToEntityFnRva = 0x0350170u; // fwEntity* (*)(const fwGuid*)
		inline constexpr std::uint32_t kGetEntityHandleFnRva = 0x3C38850u;     // uint32_t (*)(const fwGuid*)
		inline constexpr std::uint32_t kDeleteEntityHandlerRva = 0x3C06FF0u;   // DELETE_ENTITY native handler
		inline constexpr std::uint32_t kDeleteEntityCoreFnRva = 0x3C353D0u;    // dispatches m_EntityType: 2=Veh, 3=Ped, 4=Obj
	}
}
