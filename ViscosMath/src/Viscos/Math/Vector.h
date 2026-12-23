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

		constexpr Vector2& operator+=(const Vector2& other) noexcept
		{
			x += other.x;
			y += other.y;

			return *this;
		}
		constexpr Vector2& operator-=(const Vector2& other) noexcept
		{
			x -= other.x;
			y -= other.y;

			return *this;
		}

		constexpr Vector2 operator-() const noexcept
		{
			return { -x, -y };
		}
		
		constexpr Vector2 operator*(float scalar) const noexcept
		{
			return {
				scalar * x,
				scalar * y
			};
		}
		constexpr Vector2& operator*=(float scalar) noexcept
		{
			x *= scalar;
			y *= scalar;

			return *this;
		}
		constexpr Vector2 operator/(float scalar) const noexcept
		{
			return {
				x / scalar,
				y / scalar
			};
		}
		constexpr Vector2& operator/=(float scalar) noexcept
		{
			x /= scalar;
			y /= scalar;

			return *this;
		}

		constexpr float LengthSquared() const noexcept
		{
			return x * x + y * y;
		}

		float Length() const noexcept
		{
			return std::sqrt(LengthSquared());
		}

		void Normalize() noexcept
		{
			const float length = Length();

			if (length > 0.0f)
				*this /= length;
		}
		[[nodiscard]] Vector2 Normalized() const noexcept
		{
			const float length = Length();

			if (length > 0.0f)
				return *this / length;

			return {};
		}

		static constexpr float Dot(const Vector2& a, const Vector2& b) noexcept
		{
			return a.x * b.x + a.y * b.y;
		}
		
		static constexpr float Cross(const Vector2& a, const Vector2& b) noexcept
		{
			return a.x * b.y - a.y * b.x;
		}

		static constexpr float DistanceSquared(const Vector2& a, const Vector2& b) noexcept
		{
			return (b - a).LengthSquared();
		}
		static float Distance(const Vector2& a, const Vector2& b) noexcept
		{
			return std::sqrt(DistanceSquared(a, b));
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
		constexpr Vector3& operator+=(const Vector3& other) noexcept
		{
			x += other.x;
			y += other.y;
			z += other.z;

			return *this;
		}
		constexpr Vector3& operator-=(const Vector3& other) noexcept
		{
			x -= other.x;
			y -= other.y;
			z -= other.z;

			return *this;
		}

		constexpr Vector3 operator-() const noexcept
		{
			return { -x, -y, -z };
		}

		constexpr Vector3 operator*(float scalar) const noexcept 
		{
			return {
				scalar * x,
				scalar * y,
				scalar * z
			};
		}
		constexpr Vector3& operator*=(float scalar) noexcept
		{
			x *= scalar;
			y *= scalar;
			z *= scalar;

			return *this;
		}
		constexpr Vector3 operator/(float scalar) const noexcept
		{
			return {
				x / scalar,
				y / scalar,
				z / scalar
			};
		}
		constexpr Vector3& operator/=(float scalar) noexcept
		{
			x /= scalar;
			y /= scalar;
			z /= scalar;

			return *this;
		}

		constexpr float LengthSquared() const noexcept
		{
			return x * x + y * y + z * z;
		}

		float Length() const noexcept
		{
			return std::sqrt(LengthSquared());
		}

		void Normalize() noexcept
		{
			const float length = Length();

			if (length > 0.0f)
				*this /= length;
		}
		[[nodiscard]] Vector3 Normalized() const noexcept
		{
			const float length = Length();

			if (length > 0.0f)
				return *this / length;

			return {};
		}

		static constexpr float Dot(const Vector3& a, const Vector3& b) noexcept
		{
			return a.x * b.x + a.y * b.y + a.z * b.z;
		}

		static constexpr Vector3 Cross(const Vector3& a, const Vector3& b) noexcept
		{
			return {
				a.y * b.z - a.z * b.y,
				a.z * b.x - a.x * b.z,
				a.x * b.y - a.y * b.x
			};
		}

		static constexpr float DistanceSquared(const Vector3& a, const Vector3& b) noexcept
		{
			return (b - a).LengthSquared();
		}
		static float Distance(const Vector3& a, const Vector3& b) noexcept
		{
			return std::sqrt(DistanceSquared(a, b));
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
		constexpr Vector4& operator+=(const Vector4& other) noexcept
		{
			x += other.x;
			y += other.y;
			z += other.z;
			w += other.w;

			return *this;
		}
		constexpr Vector4& operator-=(const Vector4& other) noexcept
		{
			x -= other.x;
			y -= other.y;
			z -= other.z;
			w -= other.w;

			return *this;
		}
		constexpr Vector4& operator*=(const Vector4& other) noexcept
		{
			x *= other.x;
			y *= other.y;
			z *= other.z;
			w *= other.w;

			return *this;
		}
		constexpr Vector4& operator/=(const Vector4& other) noexcept
		{
			x /= other.x;
			y /= other.y;
			z /= other.z;
			w /= other.w;

			return *this;
		}

		constexpr Vector4 operator-() const noexcept
		{
			return { -x, -y, -z, -w };
		}

		constexpr Vector4 operator*(float scalar) const noexcept 
		{
			return {
				scalar * x,
				scalar * y,
				scalar * z,
				scalar * w
			};
		}
		constexpr Vector4& operator*=(float scalar) noexcept
		{
			x *= scalar;
			y *= scalar;
			z *= scalar;
			w *= scalar;

			return *this;
		}
		constexpr Vector4 operator/(float scalar) const noexcept
		{
			return {
				x / scalar,
				y / scalar,
				z / scalar,
				w / scalar
			};
		}
		constexpr Vector4& operator/=(float scalar) noexcept
		{
			x /= scalar;
			y /= scalar;
			z /= scalar;
			w /= scalar;

			return *this;
		}

		constexpr float LengthSquared() const noexcept
		{
			return x * x + y * y + z * z + w * w;
		}

		float Length() const noexcept
		{
			return std::sqrt(LengthSquared());
		}

		void Normalize() noexcept
		{
			const float length = Length();

			if (length > 0.0f)
				*this /= length;
		}
		[[nodiscard]] Vector4 Normalized() const noexcept
		{
			const float length = Length();

			if (length > 0.0f)
				return *this / length;

			return {};
		}

		static constexpr float Dot(const Vector4& a, const Vector4& b) noexcept
		{
			return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
		}

		static constexpr float DistanceSquared(const Vector4& a, const Vector4& b) noexcept
		{
			return (b - a).LengthSquared();
		}
		static float Distance(const Vector4& a, const Vector4& b) noexcept
		{
			return std::sqrt(DistanceSquared(a, b));
		}
	};

	inline constexpr Vector2 operator*(float scalar, const Vector2& vector) noexcept { return vector * scalar; }
	inline constexpr Vector3 operator*(float scalar, const Vector3& vector) noexcept { return vector * scalar; }
	inline constexpr Vector4 operator*(float scalar, const Vector4& vector) noexcept { return vector * scalar; }

}
