#include <Viscos/Math/Matrix.h>

#include <iostream>

using namespace Viscos::Math;

template<std::size_t N>
constexpr bool CheckInitialization(const Matrix<N>& matrix)
{
	for (std::size_t row = 0; row < N; ++row)
	{
		for (std::size_t col = 0; col < N; ++col)
		{
			const float expected = static_cast<float>(row * N + col + 1);

			// Check logical matrix layout
			if (matrix(row, col) != expected)
				return false;

			// Check physical column-major storage
			if (matrix.Data()[col * N + row] != expected)
				return false;
		}
	}

	return true;
}

constexpr bool TestInitialization()
{
	const Matrix2 m2 = {
		1, 2,
		3, 4
	};

	const Matrix3 m3 = {
		1, 2, 3,
		4, 5, 6,
		7, 8, 9
	};

	const Matrix4 m4 = {
		 1,  2,  3,  4,
		 5,  6,  7,  8,
		 9, 10, 11, 12,
		13, 14, 15, 16
	};

	return CheckInitialization(m2)
		&& CheckInitialization(m3)
		&& CheckInitialization(m4);
}

template<std::size_t N>
constexpr bool TestBasics()
{
	using M = Matrix<N>;

	M a;

	const M identity = M::Identity();

	for (std::size_t r = 0; r < N; ++r)
		for (std::size_t c = 0; c < N; ++c)
		{
			if (a(r, c) != 0 || identity(r, c) != (r == c ? 1 : 0))
				return false;
			a(r, c) = static_cast<float>(r * N + c + 1);
		}

	const M left = identity * a;
	const M right = a * identity;
	const M sum = 2.0f * a + a - a * 2.0f;
	M transpose = a.Transposed();
	
	for (std::size_t r = 0; r < N; ++r)
		for (std::size_t c = 0; c < N; ++c)
		{
			const float value = a(r, c);
			if (left(r, c) != value || right(r, c) != value || sum(r, c) != value
				|| a.Data()[c * N + r] != value || transpose(c, r) != value)
				return false;
		}

	transpose.Transpose();
	transpose *= transpose;
	for (std::size_t r = 0; r < N; ++r)
		for (std::size_t c = 0; c < N; ++c)
		{
			float expected = 0;
			for (std::size_t k = 0; k < N; ++k)
				expected += a(r, k) * a(k, c);
			if (transpose(r, c) != expected)
				return false;
		}

	return true;
}

constexpr bool TestVectors()
{
	Matrix2 a;
	a(0, 1) = -1;
	a(1, 0) = 1;
	const auto u = a * Vector2{ 2, 3 };

	Matrix3 b = Matrix3::Identity();
	b(2, 0) = 4;
	const auto v = b * Vector3{ 2, 3, 5 };
	return u.x == -3 && u.y == 2 && v.x == 2 && v.y == 3 && v.z == 13;
}

constexpr bool TestComposition()
{
	Matrix4 translation = Matrix4::Identity();
	translation(0, 3) = 5;
	Matrix4 scale = Matrix4::Identity();
	scale(0, 0) = 2;
	const Vector4 point{ 3, 4, 5, 1 };
	const auto p = translation * scale * point;
	const auto q = scale * translation * point;
	const auto d = translation * scale * Vector4{ 3, 4, 5, 0 };
	return p.x == 11 && p.y == 4 && p.z == 5 && p.w == 1
		&& q.x == 16 && d.x == 6 && d.w == 0;
}

static_assert(TestInitialization());

static_assert(std::is_constructible_v<Matrix2, float, float, float, float>);		// Valid argument count
static_assert(!std::is_constructible_v<Matrix2, float, float, float>);				// Invalid argument count
static_assert(!std::is_constructible_v<Matrix2, float, float, float, const char*>);	// Invalid argument type

static_assert(TestBasics<2>());
static_assert(TestBasics<3>());
static_assert(TestBasics<4>());
static_assert(TestVectors());
static_assert(TestComposition());

int main()
{
	int failures = 0;
	auto check = [&](bool passed, const char* name)
		{
			std::cout << (passed ? "[PASS] " : "[FAIL] ") << name << '\n';
			if (!passed)
				++failures;
		};

	check(TestInitialization(), "Matrix initialization and memory layout");
	check(TestBasics<2>(), "Matrix2 arithmetic, layout and transpose");
	check(TestBasics<3>(), "Matrix3 arithmetic, layout and transpose");
	check(TestBasics<4>(), "Matrix4 arithmetic, layout and transpose");
	check(TestVectors(), "Matrix2 and Matrix3 vector products");
	check(TestComposition(), "Matrix4 composition, points and directions");

	return failures;
}
