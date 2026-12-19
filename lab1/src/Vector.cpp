#include "Vector.h"

#include <algorithm>
#include <cmath>
#include <istream>
#include <ostream>
#include <stdexcept>

namespace {
constexpr double kEpsilon = 1e-10;

bool nearlyEqual(double left, double right) noexcept {
    return std::abs(left - right) <= kEpsilon;
}

void validateDivisor(double divisor) {
    if (std::abs(divisor) <= kEpsilon) {
        throw std::invalid_argument("Нельзя делить вектор на ноль");
    }
}
} // namespace

Vector::Vector() noexcept
    : x1_(0.0), y1_(0.0), z1_(0.0), x2_(0.0), y2_(0.0), z2_(0.0) {}

Vector::Vector(double x1, double y1, double z1,
               double x2, double y2, double z2) noexcept
    : x1_(x1), y1_(y1), z1_(z1), x2_(x2), y2_(y2), z2_(z2) {}

double Vector::getX1() const noexcept { return x1_; }
double Vector::getY1() const noexcept { return y1_; }
double Vector::getZ1() const noexcept { return z1_; }
double Vector::getX2() const noexcept { return x2_; }
double Vector::getY2() const noexcept { return y2_; }
double Vector::getZ2() const noexcept { return z2_; }

void Vector::setX1(double value) noexcept { x1_ = value; }
void Vector::setY1(double value) noexcept { y1_ = value; }
void Vector::setZ1(double value) noexcept { z1_ = value; }
void Vector::setX2(double value) noexcept { x2_ = value; }
void Vector::setY2(double value) noexcept { y2_ = value; }
void Vector::setZ2(double value) noexcept { z2_ = value; }

double Vector::dx() const noexcept { return x2_ - x1_; }
double Vector::dy() const noexcept { return y2_ - y1_; }
double Vector::dz() const noexcept { return z2_ - z1_; }

Vector Vector::fromComponents(double x, double y, double z) noexcept {
    return Vector(0.0, 0.0, 0.0, x, y, z);
}

double Vector::length() const noexcept {
    return std::hypot(dx(), dy(), dz());
}

bool Vector::operator==(const Vector& other) const noexcept {
    return nearlyEqual(dx(), other.dx())
        && nearlyEqual(dy(), other.dy())
        && nearlyEqual(dz(), other.dz());
}

bool Vector::operator!=(const Vector& other) const noexcept {
    return !(*this == other);
}

bool Vector::operator<(const Vector& other) const noexcept {
    return length() < other.length();
}

bool Vector::operator<=(const Vector& other) const noexcept {
    return length() <= other.length();
}

bool Vector::operator>(const Vector& other) const noexcept {
    return length() > other.length();
}

bool Vector::operator>=(const Vector& other) const noexcept {
    return length() >= other.length();
}

Vector Vector::operator+(const Vector& other) const noexcept {
    return fromComponents(dx() + other.dx(), dy() + other.dy(), dz() + other.dz());
}

Vector& Vector::operator+=(const Vector& other) noexcept {
    *this = *this + other;
    return *this;
}

Vector Vector::operator-(const Vector& other) const noexcept {
    return fromComponents(dx() - other.dx(), dy() - other.dy(), dz() - other.dz());
}

Vector& Vector::operator-=(const Vector& other) noexcept {
    *this = *this - other;
    return *this;
}

Vector Vector::operator*(const Vector& other) const noexcept {
    const double x = dy() * other.dz() - dz() * other.dy();
    const double y = dz() * other.dx() - dx() * other.dz();
    const double z = dx() * other.dy() - dy() * other.dx();
    return fromComponents(x, y, z);
}

Vector& Vector::operator*=(const Vector& other) noexcept {
    *this = *this * other;
    return *this;
}

Vector Vector::operator*(double scalar) const noexcept {
    return fromComponents(dx() * scalar, dy() * scalar, dz() * scalar);
}

Vector& Vector::operator*=(double scalar) noexcept {
    *this = *this * scalar;
    return *this;
}

Vector Vector::operator/(double scalar) const {
    validateDivisor(scalar);
    return fromComponents(dx() / scalar, dy() / scalar, dz() / scalar);
}

Vector& Vector::operator/=(double scalar) {
    validateDivisor(scalar);
    *this = *this / scalar;
    return *this;
}

double Vector::operator^(const Vector& other) const {
    const double denominator = length() * other.length();
    if (denominator <= kEpsilon) {
        throw std::invalid_argument("Угол с нулевым вектором не определён");
    }

    const double dot = dx() * other.dx() + dy() * other.dy() + dz() * other.dz();
    return std::clamp(dot / denominator, -1.0, 1.0);
}

Vector operator*(double scalar, const Vector& vector) noexcept {
    return vector * scalar;
}

std::ostream& operator<<(std::ostream& out, const Vector& vector) {
    out << '(' << vector.x1_ << ", " << vector.y1_ << ", " << vector.z1_
        << ") -> (" << vector.x2_ << ", " << vector.y2_ << ", " << vector.z2_ << ')';
    return out;
}

std::istream& operator>>(std::istream& in, Vector& vector) {
    double x1 = 0.0;
    double y1 = 0.0;
    double z1 = 0.0;
    double x2 = 0.0;
    double y2 = 0.0;
    double z2 = 0.0;
    if (in >> x1 >> y1 >> z1 >> x2 >> y2 >> z2) {
        vector = Vector(x1, y1, z1, x2, y2, z2);
    }
    return in;
}
