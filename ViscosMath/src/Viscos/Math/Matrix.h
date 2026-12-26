#pragma once

#include "Vector.h"

#include <array>
#include <cstddef>
#include <type_traits>

namespace Viscos::Math {

	// Column-major storage
	template<std::size_t N> requires (N >= 2 && N <= 4)
	struct Matrix
	{
		using Vector = std::conditional_t<N == 2, Vector2, std::conditional_t<N == 3, Vector3, Vector4>>;

		template<typename... Args> requires (sizeof...(Args) == N * N && (std::is_arithmetic_v<Args> && ...))
			constexpr Matrix(Args... values) noexcept 
		{
			std::size_t i = 0;
			((m_Data[(i % N) * N + i / N] = static_cast<float>(values), ++i), ...);
		}

		constexpr Matrix() noexcept = default;

		constexpr float& operator()(std::size_t row, std::size_t column) noexcept
		{
			return m_Data[column * N + row];
		}
		constexpr float operator()(std::size_t row, std::size_t column) const noexcept
		{
			return m_Data[column * N + row];
		}

		constexpr const float* Data() const noexcept { return m_Data.data(); }

		static constexpr Matrix Identity() noexcept
		{
			Matrix result;
			for (std::size_t i = 0; i < N; i++)
				result(i, i) = 1.0f;
			return result;
		}

		constexpr Matrix& operator+=(const Matrix& other) noexcept
		{
			for (std::size_t i = 0; i < N * N; i++)
				m_Data[i] += other.m_Data[i];
			return *this;
		}
		constexpr Matrix& operator-=(const Matrix& other) noexcept
		{
			for (std::size_t i = 0; i < N * N; i++)
				m_Data[i] -= other.m_Data[i];
			return *this;
		}

		constexpr Matrix& operator*=(float scalar) noexcept
		{
			for (float& value : m_Data)
				value *= scalar;
			return *this;
		}

		friend constexpr Matrix operator+(Matrix a, const Matrix& b) noexcept
		{
			a += b;
			return a;
		}
		friend constexpr Matrix operator-(Matrix a, const Matrix& b) noexcept
		{
			a -= b;
			return a;
		}
		friend constexpr Matrix operator*(Matrix a, float scalar) noexcept
		{
			a *= scalar;
			return a;
		}
		friend constexpr Matrix operator*(float scalar, const Matrix& a) noexcept
		{
			return a * scalar;
		}

		constexpr Vector operator*(const Vector& v) const noexcept
		{
			const auto component = [&](std::size_t row)
				{
					float sum = (*this)(row, 0) * v.x + (*this)(row, 1) * v.y;
					if constexpr (N >= 3) sum += (*this)(row, 2) * v.z;
					if constexpr (N == 4) sum += (*this)(row, 3) * v.w;
					return sum;
				};

			Vector result = { component(0), component(1) };
			if constexpr (N >= 3) result.z = component(2);
			if constexpr (N == 4) result.w = component(3);

			return result;
		}

		constexpr Matrix operator*(const Matrix& other) const noexcept
		{
			Matrix result;

			for (std::size_t col = 0; col < N; ++col)
				for (std::size_t k = 0; k < N; ++k)
					for (std::size_t row = 0; row < N; ++row)
						result(row, col) += (*this)(row, k) * other(k, col);

			return result;
		}

		constexpr Matrix& operator*=(const Matrix& other) noexcept
		{
			*this = *this * other;
			return *this;
		}

		[[nodiscard]] constexpr Matrix Transposed() const noexcept
		{
			Matrix result;
			
			for (std::size_t col = 0; col < N; ++col)
				for (std::size_t row = 0; row < N; ++row)
					result(row, col) = (*this)(col, row);
			
			return result;
		}

		constexpr void Transpose() noexcept
		{
			*this = Transposed();
		}

	private:
		std::array<float, N * N> m_Data{};
	};

	using Matrix2 = Matrix<2>;
	using Matrix3 = Matrix<3>;
	using Matrix4 = Matrix<4>;

}
