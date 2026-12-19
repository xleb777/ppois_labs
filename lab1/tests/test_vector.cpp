#include "Vector.h"

#include <gtest/gtest.h>

#include <cmath>
#include <sstream>
#include <stdexcept>

TEST(VectorTests, DefaultAndParameterizedConstruction) {
    const Vector zero;
    EXPECT_DOUBLE_EQ(0.0, zero.length());

    const Vector value(1.0, 2.0, 3.0, 4.0, 6.0, 3.0);
    EXPECT_DOUBLE_EQ(1.0, value.getX1());
    EXPECT_DOUBLE_EQ(2.0, value.getY1());
    EXPECT_DOUBLE_EQ(3.0, value.getZ1());
    EXPECT_DOUBLE_EQ(4.0, value.getX2());
    EXPECT_DOUBLE_EQ(6.0, value.getY2());
    EXPECT_DOUBLE_EQ(3.0, value.getZ2());
    EXPECT_DOUBLE_EQ(5.0, value.length());
}

TEST(VectorTests, CopyAssignmentAndCoordinateMutation) {
    const Vector original(1.0, 2.0, 3.0, 4.0, 5.0, 6.0);
    const Vector copied(original);
    EXPECT_EQ(original, copied);

    Vector assigned;
    assigned = original;
    EXPECT_EQ(original, assigned);

    assigned.setX1(-1.0);
    assigned.setY1(-2.0);
    assigned.setZ1(-3.0);
    assigned.setX2(2.0);
    assigned.setY2(3.0);
    assigned.setZ2(4.0);
    EXPECT_DOUBLE_EQ(-1.0, assigned.getX1());
    EXPECT_DOUBLE_EQ(-2.0, assigned.getY1());
    EXPECT_DOUBLE_EQ(-3.0, assigned.getZ1());
    EXPECT_DOUBLE_EQ(2.0, assigned.getX2());
    EXPECT_DOUBLE_EQ(3.0, assigned.getY2());
    EXPECT_DOUBLE_EQ(4.0, assigned.getZ2());
}

TEST(VectorTests, AdditionAndSubtractionUseVectorComponents) {
    const Vector first(2.0, 3.0, 4.0, 3.0, 5.0, 7.0);
    const Vector second(8.0, 4.0, 1.0, 11.0, 8.0, 5.0);

    const Vector sum = first + second;
    EXPECT_DOUBLE_EQ(0.0, sum.getX1());
    EXPECT_DOUBLE_EQ(4.0, sum.getX2());
    EXPECT_DOUBLE_EQ(6.0, sum.getY2());
    EXPECT_DOUBLE_EQ(7.0, sum.getZ2());

    const Vector difference = first - second;
    EXPECT_DOUBLE_EQ(-2.0, difference.getX2());
    EXPECT_DOUBLE_EQ(-2.0, difference.getY2());
    EXPECT_DOUBLE_EQ(-1.0, difference.getZ2());

    Vector changed = first;
    changed += second;
    EXPECT_EQ(sum, changed);
    changed -= second;
    EXPECT_EQ(first, changed);
}

TEST(VectorTests, CrossProductAndCompoundCrossProduct) {
    const Vector xAxis(0, 0, 0, 1, 0, 0);
    const Vector yAxis(0, 0, 0, 0, 1, 0);
    const Vector zAxis(0, 0, 0, 0, 0, 1);

    EXPECT_EQ(zAxis, xAxis * yAxis);
    Vector mutableVector = xAxis;
    mutableVector *= yAxis;
    EXPECT_EQ(zAxis, mutableVector);
    EXPECT_EQ(Vector{}, xAxis * xAxis);
}

TEST(VectorTests, ScalarMultiplicationAndDivision) {
    const Vector xAxis(0, 0, 0, 1, 0, 0);
    EXPECT_EQ(Vector(0, 0, 0, 3, 0, 0), 3.0 * xAxis);
    EXPECT_EQ(Vector(0, 0, 0, 4, 0, 0), xAxis * 4.0);

    Vector mutableVector(2, 2, 2, 5, 4, 3);
    mutableVector *= 2.0;
    EXPECT_EQ(Vector(0, 0, 0, 6, 4, 2), mutableVector);
    mutableVector /= 2.0;
    EXPECT_EQ(Vector(0, 0, 0, 3, 2, 1), mutableVector);
    EXPECT_EQ(Vector(0, 0, 0, 0.5, 0, 0), xAxis / 2.0);

    EXPECT_THROW(xAxis / 0.0, std::invalid_argument);
    EXPECT_THROW(mutableVector /= 0.0, std::invalid_argument);
    EXPECT_THROW(xAxis / 1e-12, std::invalid_argument);
}

TEST(VectorTests, CosineOfAngleAndZeroVectorHandling) {
    const Vector xAxis(0, 0, 0, 1, 0, 0);
    const Vector yAxis(0, 0, 0, 0, 1, 0);
    const Vector diagonal(0, 0, 0, 1, 1, 0);
    const Vector opposite(0, 0, 0, -1, 0, 0);

    EXPECT_NEAR(0.0, xAxis ^ yAxis, 1e-12);
    EXPECT_NEAR(1.0 / std::sqrt(2.0), xAxis ^ diagonal, 1e-12);
    EXPECT_NEAR(-1.0, xAxis ^ opposite, 1e-12);
    EXPECT_THROW(Vector{} ^ xAxis, std::invalid_argument);
    EXPECT_THROW(xAxis ^ Vector{}, std::invalid_argument);
}

TEST(VectorTests, EqualityAndLengthOrderingAreSeparate) {
    const Vector xUnit(0, 0, 0, 1, 0, 0);
    const Vector sameXUnit(4, 5, 6, 5, 5, 6);
    const Vector yUnit(0, 0, 0, 0, 1, 0);
    const Vector longVector(0, 0, 0, 3, 0, 0);

    EXPECT_EQ(xUnit, sameXUnit);
    EXPECT_NE(xUnit, yUnit);
    EXPECT_LT(xUnit, longVector);
    EXPECT_LE(xUnit, longVector);
    EXPECT_GT(longVector, xUnit);
    EXPECT_GE(longVector, xUnit);
    EXPECT_LE(xUnit, yUnit);
    EXPECT_GE(xUnit, yUnit);
    EXPECT_FALSE(longVector < xUnit);
    EXPECT_FALSE(xUnit > longVector);

    const Vector marginallyLonger(0, 0, 0, 1.0 + 5e-11, 0, 0);
    EXPECT_EQ(xUnit, marginallyLonger);
    EXPECT_LT(xUnit, marginallyLonger);
    EXPECT_GT(marginallyLonger, xUnit);
}

TEST(VectorTests, StreamInputAndOutput) {
    Vector value;
    std::istringstream input("1 2 3 4 5 6");
    input >> value;
    ASSERT_TRUE(input.good() || input.eof());
    EXPECT_DOUBLE_EQ(1.0, value.getX1());
    EXPECT_DOUBLE_EQ(6.0, value.getZ2());

    std::ostringstream output;
    output << value;
    EXPECT_NE(std::string::npos, output.str().find("(1"));
    EXPECT_NE(std::string::npos, output.str().find("(4"));

    Vector unchanged(1, 1, 1, 2, 2, 2);
    std::istringstream invalid("1 2 3 4 5");
    invalid >> unchanged;
    EXPECT_TRUE(invalid.fail());
    EXPECT_EQ(Vector(1, 1, 1, 2, 2, 2), unchanged);
}
