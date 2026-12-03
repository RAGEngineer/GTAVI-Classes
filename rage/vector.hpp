#pragma once

#include <cstdint>

#pragma pack(push, 16)
namespace rage
{
	class vector2
	{
	public:
		float x{};
		float y{};

		constexpr vector2() noexcept = default;
		constexpr vector2(float x, float y) noexcept : x(x), y(y) {}
	};

	class alignas(16) vector3
	{
	public:
		float x{};
		float y{};
		float z{};

		constexpr vector3() noexcept = default;
		constexpr vector3(float x, float y, float z) noexcept : x(x), y(y), z(z) {}

		constexpr bool operator==(const vector3& other) const noexcept
		{
			return x == other.x && y == other.y && z == other.z;
		}

		constexpr vector3 operator+(const vector3& other) const noexcept
		{
			return { x + other.x, y + other.y, z + other.z };
		}

		constexpr vector3 operator-(const vector3& other) const noexcept
		{
			return { x - other.x, y - other.y, z - other.z };
		}

		constexpr vector3 operator*(float scale) const noexcept
		{
			return { x * scale, y * scale, z * scale };
		}
	};
	static_assert(sizeof(vector3) == 0x10);

	class alignas(16) vector4
	{
	public:
		float x{};
		float y{};
		float z{};
		float w{};

		constexpr vector4() noexcept = default;
		constexpr vector4(float x, float y, float z, float w) noexcept : x(x), y(y), z(z), w(w) {}
	};
	static_assert(sizeof(vector4) == 0x10);

	class alignas(16) matrix44
	{
	public:
		vector4 rows[4]{};
	};
	static_assert(sizeof(matrix44) == 0x40);
}
#pragma pack(pop)
