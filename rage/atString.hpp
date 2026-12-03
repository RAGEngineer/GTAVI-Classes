#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace rage
{
	template <typename T>
	struct atArray
	{
		T* m_Elements{ nullptr };      // 0x0000
		std::uint16_t m_Count{ 0 };    // 0x0008
		std::uint16_t m_Capacity{ 0 }; // 0x000A
		std::uint32_t m_Pad000C{ 0 };  // 0x000C

		[[nodiscard]] std::uint16_t GetCount() const noexcept { return m_Count; }
		[[nodiscard]] std::uint16_t GetCapacity() const noexcept { return m_Capacity; }
		[[nodiscard]] bool Empty() const noexcept { return m_Count == 0; }

		[[nodiscard]] T* begin() noexcept { return m_Elements; }
		[[nodiscard]] T* end() noexcept { return m_Elements ? (m_Elements + m_Count) : nullptr; }
		[[nodiscard]] const T* begin() const noexcept { return m_Elements; }
		[[nodiscard]] const T* end() const noexcept { return m_Elements ? (m_Elements + m_Count) : nullptr; }

		[[nodiscard]] T& operator[](std::size_t index) noexcept { return m_Elements[index]; }
		[[nodiscard]] const T& operator[](std::size_t index) const noexcept { return m_Elements[index]; }
	};
	static_assert(sizeof(atArray<void*>) == 0x10);
	static_assert(offsetof(atArray<void*>, m_Elements) == 0x00);
	static_assert(offsetof(atArray<void*>, m_Count) == 0x08);
	static_assert(offsetof(atArray<void*>, m_Capacity) == 0x0A);

	class atString
	{
	public:
		struct HeapRepr
		{
			char* m_Data;                // 0x0000
			std::uint16_t m_Length;      // 0x0008
			std::uint16_t m_Allocated;   // 0x000A
			std::uint8_t m_Pad000C[3];   // 0x000C
			std::uint8_t m_Tag;          // 0x000F (0 when heap-allocated)
		};

		struct SsoRepr
		{
			char m_Data[15];             // 0x0000 (inline up to 14 chars + '\0')
			std::uint8_t m_Tag;          // 0x000F ((len & 0x7F) | 0x80)
		};

		union
		{
			HeapRepr m_Heap;
			SsoRepr m_Sso{};
		};

		static constexpr std::uint32_t kMaxInlineLength = 0x0Eu;
		static constexpr std::uint32_t kFnAssignRva = 0x001BD1F0u; // 0x1401BD1F0

		[[nodiscard]] bool IsInline() const noexcept
		{
			return (m_Sso.m_Tag & 0x80u) != 0u;
		}

		[[nodiscard]] std::uint16_t GetLength() const noexcept
		{
			return IsInline()
				? static_cast<std::uint16_t>(m_Sso.m_Tag & 0x7Fu)
				: m_Heap.m_Length;
		}

		[[nodiscard]] const char* c_str() const noexcept
		{
			if (IsInline())
				return m_Sso.m_Data;
			return m_Heap.m_Data ? m_Heap.m_Data : "";
		}

		[[nodiscard]] bool Empty() const noexcept
		{
			return GetLength() == 0;
		}
	};
	static_assert(sizeof(atString) == 0x10);
	static_assert(offsetof(atString, m_Heap) == 0x00);
	static_assert(offsetof(atString::HeapRepr, m_Data) == 0x00);
	static_assert(offsetof(atString::HeapRepr, m_Length) == 0x08);
	static_assert(offsetof(atString::HeapRepr, m_Allocated) == 0x0A);
	static_assert(offsetof(atString::HeapRepr, m_Tag) == 0x0F);
	static_assert(offsetof(atString::SsoRepr, m_Tag) == 0x0F);
}
