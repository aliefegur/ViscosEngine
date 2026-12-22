#pragma once

#include <cmath>

namespace Viscos::Math {

	struct Vector2
	{
		float x = 0.0f;
		float y = 0.0f;

		constexpr Vector2 operator+(const Vector2& other) const noexcept
		{
			return {
				x + other.x,
				y + other.y
			};
		}
		constexpr Vector2 operator-(const Vector2& other) const noexcept
		{
			return {
				x - other.x,
				y - other.y
			};
		}

		float LengthSquared() const noexcept
		{
			return x * x + y * y;
		}

		float Length() const noexcept
		{
			return std::sqrt(LengthSquared());
		}
	};

	struct Vector3
	{
		float x = 0.0f;
		float y = 0.0f; 
		float z = 0.0f;

		constexpr Vector3 operator+(const Vector3& other) const noexcept
		{
			return {
				x + other.x,
				y + other.y,
				z + other.z
			};
		}
		constexpr Vector3 operator-(const Vector3& other) const noexcept
		{
			return {
				x - other.x,
				y - other.y,
				z - other.z
			};
		}

		float LengthSquared() const noexcept
		{
			return x * x + y * y + z * z;
		}

		float Length() const noexcept
		{
			return std::sqrt(LengthSquared());
		}
	};

	struct Vector4
	{
		float x = 0.0f;
		float y = 0.0f;
		float z = 0.0f;
		float w = 0.0f;

		constexpr Vector4 operator+(const Vector4& other) const noexcept
		{
			return {
				x + other.x,
				y + other.y,
				z + other.z,
				w + other.w
			};
		}
		constexpr Vector4 operator-(const Vector4& other) const noexcept
		{
			return {
				x - other.x,
				y - other.y,
				z - other.z,
				w - other.w
			};
		}

		float LengthSquared() const noexcept
		{
			return x * x + y * y + z * z + w * w;
		}

		float Length() const noexcept
		{
			return std::sqrt(LengthSquared());
		}
	};

}
