#include <Viscos/Math/Transformations.h>

#include <iostream>
#include <cmath>
#include <numbers>

using namespace Viscos::Math;

constexpr float Pi = std::numbers::pi_v<float>;

bool NearlyEqual(float a, float b, float epsilon = 1e-5f)
{
    return std::abs(a - b) <= epsilon;
}

bool VectorEqual(const Vector4& a, const Vector4& b, float epsilon = 1e-5f)
{
    return NearlyEqual(a.x, b.x, epsilon)
        && NearlyEqual(a.y, b.y, epsilon)
        && NearlyEqual(a.z, b.z, epsilon)
        && NearlyEqual(a.w, b.w, epsilon);
}

bool MatrixEqual(const Matrix4& a, const Matrix4& b, float epsilon = 1e-5f)
{
    for (std::size_t row = 0; row < 4; ++row)
        for (std::size_t col = 0; col < 4; ++col)
            if (!NearlyEqual(a(row, col), b(row, col), epsilon))
                return false;

    return true;
}

// Translation tests

bool TestTranslation()
{
    const Matrix4 translation = Translate({ 3, 4, 5 });
    const Vector4 point{ 1, 2, 3, 1 };

    return VectorEqual(
        translation * point,
        { 4, 6, 8, 1 }
    );
}

bool TestTranslationDirection()
{
    const Matrix4 translation = Translate({ 3, 4, 5 });
    const Vector4 direction{ 1, 2, 3, 0 };

    return VectorEqual(translation * direction, direction);
}

bool TestTranslationIdentity()
{
    return MatrixEqual(
        Translate({ 0, 0, 0 }),
        Matrix4::Identity()
    );
}

// Scale tests

bool TestScale()
{
    const Matrix4 scale = Scale({ 2, 3, 4 });
    const Vector4 point{ 1, 2, 3, 1 };

    return VectorEqual(
        scale * point,
        { 2, 6, 12, 1 }
    );
}

bool TestNegativeScale()
{
    const Matrix4 scale = Scale({ -1, 1, -1 });
    const Vector4 point{ 1, 2, 3, 1 };

    return VectorEqual(
        scale * point,
        { -1, 2, -3, 1 }
    );
}

bool TestZeroScale()
{
    const Matrix4 scale = Scale({ 0, 0, 0 });
    const Vector4 point{ 1, 2, 3, 1 };

    return VectorEqual(
        scale * point,
        { 0, 0, 0, 1 }
    );
}

bool TestScaleIdentity()
{
    return MatrixEqual(
        Scale({ 1, 1, 1 }),
        Matrix4::Identity()
    );
}

// Elementary rotation tests

bool TestRotateX()
{
    const Matrix4 rotation = RotateX(Pi / 2.0f);
    const Vector4 point{ 0, 1, 0, 1 };

    return VectorEqual(
        rotation * point,
        { 0, 0, 1, 1 }
    );
}

bool TestRotateY()
{
    const Matrix4 rotation = RotateY(Pi / 2.0f);
    const Vector4 point{ 0, 0, 1, 1 };

    return VectorEqual(
        rotation * point,
        { 1, 0, 0, 1 }
    );
}

bool TestRotateZ()
{
    const Matrix4 rotation = RotateZ(Pi / 2.0f);
    const Vector4 point{ 1, 0, 0, 1 };

    return VectorEqual(
        rotation * point,
        { 0, 1, 0, 1 }
    );
}

bool TestNegativeRotation()
{
    const Matrix4 rotation = RotateZ(-Pi / 2.0f);
    const Vector4 point{ 1, 0, 0, 1 };

    return VectorEqual(
        rotation * point,
        { 0, -1, 0, 1 }
    );
}

bool TestRotationIdentity()
{
    const Matrix4 identity = Matrix4::Identity();

    return MatrixEqual(RotateX(0), identity)
        && MatrixEqual(RotateY(0), identity)
        && MatrixEqual(RotateZ(0), identity)
        && MatrixEqual(Rotate({ 1, 0, 0 }, 0), identity);
}

// Axis-angle rotation tests

bool TestAxisAngleRotation()
{
    constexpr float angle = Pi / 3.0f;

    return MatrixEqual(Rotate({ 1, 0, 0 }, angle), RotateX(angle))
        && MatrixEqual(Rotate({ 0, 1, 0 }, angle), RotateY(angle))
        && MatrixEqual(Rotate({ 0, 0, 1 }, angle), RotateZ(angle));
}

bool TestNonNormalizedAxis()
{
    constexpr float angle = Pi / 3.0f;

    return MatrixEqual(
        Rotate({ 5, 0, 0 }, angle),
        RotateX(angle)
    );
}

bool TestArbitraryAxis()
{
    const Vector3 axis = Vector3{ 1, 1, 1 }.Normalized();
    const Matrix4 rotation = Rotate(axis, 2.0f * Pi / 3.0f);

    return VectorEqual(
        rotation * Vector4{ 1, 0, 0, 0 },
        { 0, 1, 0, 0 }
    );
}

bool TestRotationAxisPreservation()
{
    const Vector3 axis = Vector3{ 1, 2, 3 }.Normalized();
    const Matrix4 rotation = Rotate(axis, Pi / 3.0f);

    const Vector4 direction{ axis.x, axis.y, axis.z, 0 };

    return VectorEqual(rotation * direction, direction);
}

bool TestRotationOrthogonality()
{
    const Vector3 axis = Vector3{ 1, 2, 3 }.Normalized();
    const Matrix4 rotation = Rotate(axis, Pi / 3.0f);

    return MatrixEqual(
        rotation.Transposed() * rotation,
        Matrix4::Identity()
    );
}

// Transformation composition tests

bool TestTransformComposition()
{
    const Matrix4 translation = Translate({ 5, 0, 0 });
    const Matrix4 rotation = RotateZ(Pi / 2.0f);
    const Matrix4 scale = Scale({ 2, 3, 4 });

    const Matrix4 transform = translation * rotation * scale;
    const Vector4 point{ 1, 0, 0, 1 };

    return VectorEqual(
        transform * point,
        { 5, 2, 0, 1 }
    );
}

bool TestTransformOrder()
{
    const Matrix4 translation = Translate({ 5, 0, 0 });
    const Matrix4 scale = Scale({ 2, 2, 2 });

    const Vector4 point{ 1, 0, 0, 1 };

    const Vector4 a = translation * scale * point;
    const Vector4 b = scale * translation * point;

    return VectorEqual(a, { 7, 0, 0, 1 }) && VectorEqual(b, { 12, 0, 0, 1 });
}

int main()
{
    int failures = 0;

    auto check = [&](bool passed, const char* name)
        {
            std::cout << (passed ? "[PASS] " : "[FAIL] ") << name << '\n';

            if (!passed)
                ++failures;
        };

    // Translation
    check(TestTranslation(), "Translation");
    check(TestTranslationDirection(), "Translation of direction");
    check(TestTranslationIdentity(), "Translation identity");

    // Scale
    check(TestScale(), "Scale");
    check(TestNegativeScale(), "Negative scale");
    check(TestZeroScale(), "Zero scale");
    check(TestScaleIdentity(), "Scale identity");

    // Elementary rotations
    check(TestRotateX(), "Rotation around X axis");
    check(TestRotateY(), "Rotation around Y axis");
    check(TestRotateZ(), "Rotation around Z axis");
    check(TestNegativeRotation(), "Negative rotation");
    check(TestRotationIdentity(), "Rotation identity");

    // Axis-angle rotations
    check(TestAxisAngleRotation(), "Axis-angle rotation");
    check(TestNonNormalizedAxis(), "Non-normalized axis");
    check(TestArbitraryAxis(), "Arbitrary axis rotation");
    check(TestRotationAxisPreservation(), "Rotation axis preservation");
    check(TestRotationOrthogonality(), "Rotation orthogonality");

    // Composition
    check(TestTransformComposition(), "TRS composition");
    check(TestTransformOrder(), "Transformation order");

    return failures;
}
