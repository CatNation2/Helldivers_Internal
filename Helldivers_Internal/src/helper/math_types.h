#pragma once
#include <cmath> // For std::sqrt

class Vector3 {
public:
    float x, y, z;

    // Default constructor
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}

    // Constructor with values
    Vector3(float x_val, float y_val, float z_val) : x(x_val), y(y_val), z(z_val) {}

    // Vector addition
    Vector3 operator+(const Vector3& other) const {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }

    Vector3 operator-(const Vector3& other) const {
        return Vector3(x - other.x, y - other.y, z - other.z);
    }

    // Scalar multiplication
    Vector3 operator*(float scalar) const {
        return Vector3(x * scalar, y * scalar, z * scalar);
    }

    // Calculate magnitude (length)
    float length() const {
        return std::sqrt(x * x + y * y + z * z);
    }

    float dot(const Vector3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }

    // Normalize the vector
    Vector3 normalize() const {
        float len = length();
        if (len > 0) {
            return Vector3(x / len, y / len, z / len);
        }
        return Vector3(); // Return zero vector if length is zero
    }
};