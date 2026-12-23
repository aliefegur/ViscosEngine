#include <Viscos/Math/Vector.h>

#include <iostream>
#include <cmath>

using namespace Viscos::Math;

bool NearlyEqual(float a, float b, float epsilon = 1e-6f)
{
    return std::abs(a - b) <= epsilon;
}

bool Check(bool condition, const char* name)
{
    if (condition)
        std::cout << "[PASS] " << name << '\n';
    else
        std::cerr << "[FAIL] " << name << '\n';

    return condition;
}

bool TestVector2Addition()
{
    const Vector2 a{ 1.0f, 2.0f };
    const Vector2 b{ 3.0f, 4.0f };

    const Vector2 result = a + b;

    return Check(
        NearlyEqual(result.x, 4.0f) &&
        NearlyEqual(result.y, 6.0f),
        "Vector2 addition"
    );
}

bool TestVector2Length()
{
    const Vector2 v{ 3.0f, 4.0f };

    return Check(
        NearlyEqual(v.Length(), 5.0f),
        "Vector2 length"
    );
}

bool TestVector2Normalization()
{
    const Vector2 v{ 3.0f, 4.0f };
    const Vector2 result = v.Normalized();

    return Check(
        NearlyEqual(result.x, 0.6f) &&
        NearlyEqual(result.y, 0.8f) &&
        NearlyEqual(result.Length(), 1.0f),
        "Vector2 normalization"
    );
}

bool TestVector3Cross()
{
    const Vector3 a{ 1.0f, 0.0f, 0.0f };
    const Vector3 b{ 0.0f, 1.0f, 0.0f };

    const Vector3 result = Vector3::Cross(a, b);

    return Check(
        NearlyEqual(result.x, 0.0f) &&
        NearlyEqual(result.y, 0.0f) &&
        NearlyEqual(result.z, 1.0f),
        "Vector3 cross product"
    );
}

int main()
{
    bool passed = true;

    passed &= TestVector2Addition();
    passed &= TestVector2Length();
    passed &= TestVector2Normalization();
    passed &= TestVector3Cross();

    return passed ? 0 : 1;
}
