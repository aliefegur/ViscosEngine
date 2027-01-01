#pragma once

#include "Matrix.h"

namespace Viscos::Math
{
	static constexpr Matrix4 Translate(const Vector3& position) noexcept
	{
		return
		{
			1.0f,	0.0f,	0.0f,	position.x,
			0.0f,	1.0f,	0.0f,	position.y,
			0.0f,	0.0f,	1.0f,	position.z,
			0.0f,	0.0f,	0.0f,	1.0f
		};
	}

	static constexpr Matrix4 Scale(const Vector3& scale) noexcept
	{
		return
		{
			scale.x,	0.0f,		0.0f,		0.0f,
			0.0f,		scale.y,	0.0f,		0.0f,
			0.0f,		0.0f,		scale.z,	0.0f,
			0.0f,		0.0f,		0.0f,		1.0f
		};
	}

	static Matrix4 RotateX(float radians) noexcept
	{
		const float costheta = std::cosf(radians);
		const float sintheta = std::sinf(radians);

		return 
		{
			1.0f,	0.0f,		0.0f,		0.0f,
			0.0f,	costheta,	-sintheta,	0.0f,
			0.0f,	sintheta,	costheta,	0.0f,
			0.0f,	0.0f,		0.0f,		1.0f
		};
	}
	static Matrix4 RotateY(float radians) noexcept
	{
		const float costheta = std::cosf(radians);
		const float sintheta = std::sinf(radians);

		return
		{
			costheta,	0.0f,	sintheta,	0.0f,
			0.0f,		1.0f,	0.0f,		0.0f,
			-sintheta,	0.0f,	costheta,	0.0f,
			0.0f,		0.0f,	0.0f,		1.0f
		};
	}
	static Matrix4 RotateZ(float radians) noexcept
	{
		const float costheta = std::cosf(radians);
		const float sintheta = std::sinf(radians);

		return
		{
			costheta,	-sintheta,	0.0f,	0.0f,
			sintheta,	costheta,	0.0f,	0.0f,
			0.0f,		0.0f,		1.0f,	0.0f,
			0.0f,		0.0f,		0.0f,	1.0f
		};
	}

	static Matrix4 Rotate(const Vector3& axis, float radians) noexcept
	{
		const float c = std::cosf(radians);
		const float s = std::sinf(radians);
		const float t = 1 - c;
		const Vector3 a = axis.Normalized();

		return
		{
			t * a.x * a.x + c,			t * a.x * a.y - s * a.z,	t * a.x * a.z + s * a.y,	0.0f,
			t * a.x * a.y + s * a.z,	t * a.y * a.y + c,			t * a.y * a.z - s * a.x,	0.0f,
			t * a.x * a.z - s * a.y,	t * a.y * a.z + s * a.x,	t * a.z * a.z + c,			0.0f,
			0.0f,						0.0f,						0.0f,						1.0f
		};
	}

	constexpr Matrix4 Orthographic(float left, float right, float bottom, float top, float nearPlane, float farPlane) noexcept
	{
		return
		{
			2.0f / (right - left),	0.0f,					0.0f,							-(right + left) / (right - left),
			0.0f,					2.0f / (top - bottom),	0.0f,							-(top + bottom) / (top - bottom),
			0.0f,					0.0f,					1.0f / (farPlane - nearPlane),	-nearPlane / (farPlane - nearPlane),
			0.0f,					0.0f,					0.0f,							1.0f
		};
	}
}
