#pragma once

#include <cstdint>

namespace rage
{
	using scrNativeHash = std::uint64_t;

	struct alignas(8) scrGuid
	{
		std::uint64_t Low{};
		std::uint64_t High{};

		constexpr bool IsValid() const noexcept { return Low != 0 || High != 0; }
		constexpr bool operator==(const scrGuid& rhs) const noexcept { return Low == rhs.Low && High == rhs.High; }
		constexpr bool operator!=(const scrGuid& rhs) const noexcept { return !(*this == rhs); }
	};
	static_assert(sizeof(scrGuid) == 0x10);

	struct alignas(16) scrVector3
	{
		float x{};
		float y{};
		float z{};
		float w{};
	};
	static_assert(sizeof(scrVector3) == 0x10);

	struct Any
	{
		std::uint64_t Value{};
		constexpr Any() noexcept = default;
		constexpr Any(std::uint64_t v) noexcept : Value(v) {}
		template<typename T>
		constexpr Any(T* ptr) noexcept : Value(reinterpret_cast<std::uint64_t>(ptr)) {}
		constexpr operator std::uint64_t() const noexcept { return Value; }
	};
	static_assert(sizeof(Any) == 0x08);

	class scrNativeCallContext
	{
	public:
		void* m_ReturnValue{};          // 0x0000
		std::uint32_t m_ArgCount{};     // 0x0008
		std::uint32_t m_Pad000C{};      // 0x000C
		std::uint64_t* m_Args{};        // 0x0010 (< 0 for hash query)
		std::uint32_t m_DataCount{};    // 0x0018
		std::uint32_t m_Reserved{};     // 0x001C
	};
	static_assert(sizeof(scrNativeCallContext) == 0x20);

	using scrNativeHandler = void(*)(scrNativeCallContext*);
}
