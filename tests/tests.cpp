#include <gtest/gtest.h>
#include "../include/triangle.hpp"
#include "../include/hexagon.hpp"
#include "../include/octagon.hpp"
#include "../include/array.hpp"
#include <memory>
#include <cmath>
#include <sstream>

// Вспомогательная функция для сравнения double с допуском
bool doubleEquals(double a, double b, double epsilon = 1e-6) {
    return std::abs(a - b) < epsilon;
}

// Тесты для Triangle
TEST(TriangleTest, DefaultConstructor) {
    Triangle<double> triangle;
    EXPECT_NO_THROW(triangle.area());
    EXPECT_NO_THROW(triangle.geometricCenter());
}

TEST(TriangleTest, AreaCalculation) {
    std::array<std::unique_ptr<Point<double>>, 3> points = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.0, 1.0)
    };
    
    Triangle<double> triangle(points);
    EXPECT_TRUE(doubleEquals(triangle.area(), 0.5));
}

TEST(TriangleTest, AreaCalculationLarge) {
    std::array<std::unique_ptr<Point<double>>, 3> points = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(4.0, 0.0),
        std::make_unique<Point<double>>(0.0, 3.0)
    };
    
    Triangle<double> triangle(points);
    EXPECT_TRUE(doubleEquals(triangle.area(), 6.0)); 
}

TEST(TriangleTest, GeometricCenter) {
    std::array<std::unique_ptr<Point<double>>, 3> points = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(3.0, 0.0),
        std::make_unique<Point<double>>(0.0, 3.0)
    };
    
    Triangle<double> triangle(points);
    auto center = triangle.geometricCenter();
    EXPECT_TRUE(doubleEquals(center->getX(), 1.0));
    EXPECT_TRUE(doubleEquals(center->getY(), 1.0));
}

TEST(TriangleTest, EqualityOperator) {
    std::array<std::unique_ptr<Point<double>>, 3> points1 = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.0, 1.0)
    };
    
    std::array<std::unique_ptr<Point<double>>, 3> points2 = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.0, 1.0)
    };
    
    Triangle<double> triangle1(points1);
    Triangle<double> triangle2(points2);
    
    EXPECT_TRUE(triangle1.operator==(triangle2));
}

TEST(TriangleTest, InequalityOperator) {
    std::array<std::unique_ptr<Point<double>>, 3> points1 = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.0, 1.0)
    };
    
    std::array<std::unique_ptr<Point<double>>, 3> points2 = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(2.0, 0.0),
        std::make_unique<Point<double>>(0.0, 2.0)
    };
    
    Triangle<double> triangle1(points1);
    Triangle<double> triangle2(points2);
    
    EXPECT_FALSE(triangle1.operator==(triangle2));
}

TEST(TriangleTest, ZeroAreaTriangle) {
    std::array<std::unique_ptr<Point<double>>, 3> points = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 1.0),
        std::make_unique<Point<double>>(2.0, 2.0)
    };
    
    Triangle<double> triangle(points);
    EXPECT_TRUE(doubleEquals(triangle.area(), 0.0));
}

TEST(TriangleTest, CopyConstructor) {
    std::array<std::unique_ptr<Point<double>>, 3> points = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.0, 1.0)
    };
    
    Triangle<double> original(points);
    Triangle<double> copy(original);
    
    EXPECT_TRUE(original.operator==(copy));
}

TEST(TriangleTest, MoveConstructor) {
    std::array<std::unique_ptr<Point<double>>, 3> points = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.0, 1.0)
    };
    
    Triangle<double> original(points);
    Triangle<double> moved(std::move(original));
    
    // Проверяем, что moved имеет правильную площадь
    EXPECT_TRUE(doubleEquals(moved.area(), 0.5));
}

TEST(TriangleTest, PrintVertices) {
    std::array<std::unique_ptr<Point<double>>, 3> points = {
        std::make_unique<Point<double>>(1.0, 2.0),
        std::make_unique<Point<double>>(3.0, 4.0),
        std::make_unique<Point<double>>(5.0, 6.0)
    };
    
    Triangle<double> triangle(points);
    std::ostringstream oss;
    triangle.printVertices(oss);
    
    std::string output = oss.str();
    EXPECT_TRUE(output.find("Triangle vertices:") != std::string::npos);
}

// Тесты для Hexagon
TEST(HexagonTest, DefaultConstructor) {
    Hexagon<double> hexagon;
    EXPECT_NO_THROW(hexagon.area());
    EXPECT_NO_THROW(hexagon.geometricCenter());
}

TEST(HexagonTest, AreaCalculation) {
    // Правильный шестиугольник с радиусом 1
    std::array<std::unique_ptr<Point<double>>, 6> points = {
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.5, 0.8660254),
        std::make_unique<Point<double>>(-0.5, 0.8660254),
        std::make_unique<Point<double>>(-1.0, 0.0),
        std::make_unique<Point<double>>(-0.5, -0.8660254),
        std::make_unique<Point<double>>(0.5, -0.8660254)
    };
    
    Hexagon<double> hexagon(points);
    double area = hexagon.area();
    // Площадь правильного шестиугольника со стороной 1: (3√3)/2 ≈ 2.598076
    EXPECT_TRUE(doubleEquals(area, 2.598076, 1e-4));
}

TEST(HexagonTest, GeometricCenter) {
    std::array<std::unique_ptr<Point<double>>, 6> points = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(2.0, 0.0),
        std::make_unique<Point<double>>(3.0, 1.0),
        std::make_unique<Point<double>>(2.0, 2.0),
        std::make_unique<Point<double>>(0.0, 2.0),
        std::make_unique<Point<double>>(-1.0, 1.0)
    };
    
    Hexagon<double> hexagon(points);
    auto center = hexagon.geometricCenter();
    
    double expectedX = (0.0 + 2.0 + 3.0 + 2.0 + 0.0 + (-1.0)) / 6.0;
    double expectedY = (0.0 + 0.0 + 1.0 + 2.0 + 2.0 + 1.0) / 6.0;
    
    EXPECT_TRUE(doubleEquals(center->getX(), expectedX));
    EXPECT_TRUE(doubleEquals(center->getY(), expectedY));
}

TEST(HexagonTest, EqualityOperator) {
    std::array<std::unique_ptr<Point<double>>, 6> points1 = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(1.5, 0.866),
        std::make_unique<Point<double>>(1.0, 1.732),
        std::make_unique<Point<double>>(0.0, 1.732),
        std::make_unique<Point<double>>(-0.5, 0.866)
    };
    
    std::array<std::unique_ptr<Point<double>>, 6> points2 = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(1.5, 0.866),
        std::make_unique<Point<double>>(1.0, 1.732),
        std::make_unique<Point<double>>(0.0, 1.732),
        std::make_unique<Point<double>>(-0.5, 0.866)
    };
    
    Hexagon<double> hexagon1(points1);
    Hexagon<double> hexagon2(points2);
    
    EXPECT_TRUE(hexagon1.operator==(hexagon2));
}

// Тесты для Octagon
TEST(OctagonTest, DefaultConstructor) {
    Octagon<double> octagon;
    EXPECT_NO_THROW(octagon.area());
    EXPECT_NO_THROW(octagon.geometricCenter());
}

TEST(OctagonTest, GeometricCenter) {
    std::array<std::unique_ptr<Point<double>>, 8> points;
    for (int i = 0; i < 8; ++i) {
        points[i] = std::make_unique<Point<double>>(static_cast<double>(i), static_cast<double>(i));
    }
    
    Octagon<double> octagon(points);
    auto center = octagon.geometricCenter();
    
    double expected = (0 + 1 + 2 + 3 + 4 + 5 + 6 + 7) / 8.0;
    EXPECT_TRUE(doubleEquals(center->getX(), expected));
    EXPECT_TRUE(doubleEquals(center->getY(), expected));
}

TEST(OctagonTest, AreaCalculation) {
    // Правильный восьмиугольник с радиусом 1
    std::array<std::unique_ptr<Point<double>>, 8> points = {
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.7071, 0.7071),
        std::make_unique<Point<double>>(0.0, 1.0),
        std::make_unique<Point<double>>(-0.7071, 0.7071),
        std::make_unique<Point<double>>(-1.0, 0.0),
        std::make_unique<Point<double>>(-0.7071, -0.7071),
        std::make_unique<Point<double>>(0.0, -1.0),
        std::make_unique<Point<double>>(0.7071, -0.7071)
    };
    
    Octagon<double> octagon(points);
    double area = octagon.area();
    // Площадь правильного восьмиугольника со стороной √2-1: ~2.828
    EXPECT_TRUE(area > 2.0 && area < 3.5);
}

TEST(OctagonTest, EqualityOperator) {
    std::array<std::unique_ptr<Point<double>>, 8> points1;
    std::array<std::unique_ptr<Point<double>>, 8> points2;
    
    for (int i = 0; i < 8; ++i) {
        points1[i] = std::make_unique<Point<double>>(i * 1.0, i * 1.0);
        points2[i] = std::make_unique<Point<double>>(i * 1.0, i * 1.0);
    }
    
    Octagon<double> octagon1(points1);
    Octagon<double> octagon2(points2);
    
    EXPECT_TRUE(octagon1.operator==(octagon2));
}

// Граничные тесты
TEST(BoundaryTest, IntegerCoordinates) {
    std::array<std::unique_ptr<Point<int>>, 3> points = {
        std::make_unique<Point<int>>(0, 0),
        std::make_unique<Point<int>>(2, 0),
        std::make_unique<Point<int>>(0, 2)
    };
    
    Triangle<int> triangle(points);
    EXPECT_EQ(triangle.area(), 2); // (2*2)/2 = 2
}

TEST(BoundaryTest, FloatCoordinates) {
    std::array<std::unique_ptr<Point<float>>, 3> points = {
        std::make_unique<Point<float>>(0.0f, 0.0f),
        std::make_unique<Point<float>>(2.0f, 0.0f),
        std::make_unique<Point<float>>(0.0f, 2.0f)
    };
    
    Triangle<float> triangle(points);
    EXPECT_TRUE(doubleEquals(triangle.area(), 2.0f));
}

TEST(BoundaryTest, CloneOperation) {
    std::array<std::unique_ptr<Point<double>>, 3> points = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.0, 1.0)
    };
    
    Triangle<double> original(points);
    auto clone = original.clone();
    
    EXPECT_TRUE(original.operator==(*clone));
}

TEST(BoundaryTest, AssignmentOperator) {
    std::array<std::unique_ptr<Point<double>>, 3> points1 = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.0, 1.0)
    };
    
    std::array<std::unique_ptr<Point<double>>, 3> points2 = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(2.0, 0.0),
        std::make_unique<Point<double>>(0.0, 2.0)
    };
    
    Triangle<double> triangle1(points1);
    Triangle<double> triangle2(points2);
    
    triangle2 = triangle1;
    EXPECT_TRUE(triangle1.operator==(triangle2));
}

TEST(BoundaryTest, DoubleConversion) {
    std::array<std::unique_ptr<Point<double>>, 3> points = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.0, 1.0)
    };
    
    Triangle<double> triangle(points);
    double area = static_cast<double>(triangle);
    EXPECT_TRUE(doubleEquals(area, 0.5));
}

// Тесты на исключения и особые случаи
TEST(EdgeCaseTest, CollinearPoints) {
    std::array<std::unique_ptr<Point<double>>, 3> points = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 1.0),
        std::make_unique<Point<double>>(2.0, 2.0)
    };
    
    Triangle<double> triangle(points);
    EXPECT_TRUE(doubleEquals(triangle.area(), 0.0));
}

TEST(EdgeCaseTest, NegativeCoordinates) {
    std::array<std::unique_ptr<Point<double>>, 3> points = {
        std::make_unique<Point<double>>(-1.0, -1.0),
        std::make_unique<Point<double>>(-1.0, -3.0),
        std::make_unique<Point<double>>(-4.0, -1.0)
    };
    
    Triangle<double> triangle(points);
    // Площадь всегда положительная
    EXPECT_TRUE(triangle.area() > 0);
}

TEST(ArrayTest, AddAndSize) {
    Array<double> array;
    EXPECT_EQ(array.size(), 0);
    
    // Создаем треугольник
    std::array<std::unique_ptr<Point<double>>, 3> points = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.0, 1.0)
    };
    auto triangle = std::make_shared<Triangle<double>>(points);
    
    array.add(triangle);
    EXPECT_EQ(array.size(), 1);
}

TEST(ArrayTest, TotalArea) {
    Array<double> array;
    
    // Добавляем два треугольника
    std::array<std::unique_ptr<Point<double>>, 3> points1 = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.0, 1.0)
    };
    auto triangle1 = std::make_shared<Triangle<double>>(points1);
    
    std::array<std::unique_ptr<Point<double>>, 3> points2 = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(2.0, 0.0),
        std::make_unique<Point<double>>(0.0, 2.0)
    };
    auto triangle2 = std::make_shared<Triangle<double>>(points2);
    
    array.add(triangle1);
    array.add(triangle2);
    
    EXPECT_DOUBLE_EQ(array.totalArea(), 2.5); // 0.5 + 2.0
}

TEST(ArrayTest, RemoveFigure) {
    Array<double> array;
    
    std::array<std::unique_ptr<Point<double>>, 3> points = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.0, 1.0)
    };
    auto triangle = std::make_shared<Triangle<double>>(points);
    
    array.add(triangle);
    EXPECT_EQ(array.size(), 1);
    
    array.remove(0);
    EXPECT_EQ(array.size(), 0);
}

TEST(ArrayTest, GetFigure) {
    Array<double> array;
    
    std::array<std::unique_ptr<Point<double>>, 3> points = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.0, 1.0)
    };
    auto triangle = std::make_shared<Triangle<double>>(points);
    
    array.add(triangle);
    
    auto retrieved = array.get(0);
    EXPECT_TRUE(retrieved != nullptr);
    EXPECT_DOUBLE_EQ(retrieved->area(), 0.5);
}

TEST(ArrayTest, MixedFigures) {
    Array<double> array;
    
    // Треугольник
    std::array<std::unique_ptr<Point<double>>, 3> triPoints = {
        std::make_unique<Point<double>>(0.0, 0.0),
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.0, 1.0)
    };
    auto triangle = std::make_shared<Triangle<double>>(triPoints);
    
    // Шестиугольник
    std::array<std::unique_ptr<Point<double>>, 6> hexPoints = {
        std::make_unique<Point<double>>(1.0, 0.0),
        std::make_unique<Point<double>>(0.5, 0.866),
        std::make_unique<Point<double>>(-0.5, 0.866),
        std::make_unique<Point<double>>(-1.0, 0.0),
        std::make_unique<Point<double>>(-0.5, -0.866),
        std::make_unique<Point<double>>(0.5, -0.866)
    };
    auto hexagon = std::make_shared<Hexagon<double>>(hexPoints);
    
    array.add(triangle);
    array.add(hexagon);
    
    EXPECT_EQ(array.size(), 2);
    EXPECT_GT(array.totalArea(), 0.0);
}

TEST(ArrayTest, EmptyArrayOperations) {
    Array<double> array;
    
    EXPECT_EQ(array.size(), 0);
    EXPECT_DOUBLE_EQ(array.totalArea(), 0.0);
    
    // Удаление из пустого массива не должно падать
    EXPECT_NO_THROW(array.remove(0));
    
    // Получение из пустого массива
    auto figure = array.get(0);
    EXPECT_TRUE(figure == nullptr);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}