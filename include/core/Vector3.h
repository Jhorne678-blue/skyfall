#pragma once
#include <cmath>

class Vector3 {
public:
    float x, y, z;

    Vector3(float x = 0.0f, float y = 0.0f, float z = 0.0f);

    // Vector operations
    Vector3 operator+(const Vector3& other) const;
    Vector3 operator-(const Vector3& other) const;
    Vector3 operator*(float scalar) const;
    Vector3& operator+=(const Vector3& other);

    float distance(const Vector3& other) const;
    float magnitude() const;
    Vector3 normalized() const;
};
