#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP

#include "figure.hpp"
#include <memory>
#include <array>

template <typename T>
class Triangle : public Figure<T> {
private:
    std::array<std::unique_ptr<Point<T>>, 3> vertices;
    
public:
    Triangle();
    Triangle(const std::array<std::unique_ptr<Point<T>>, 3>& points);
    
    std::unique_ptr<Point<T>> geometricCenter() const override; 
    T area() const override;
    void printVertices(std::ostream& os) const override;
    void readVertices(std::iostream& is) override;  
    
    bool operator==(const Figure<T>& other) const override;
    Triangle& operator=(const Figure<T>& other) override;
    
    Triangle(const Triangle& other);
    Triangle& operator=(const Triangle& other);
    Triangle(Triangle&& other) noexcept;
    Triangle& operator=(Triangle&& other) noexcept;
    
    std::unique_ptr<Figure<T>> clone() const override;
    
    const std::array<std::unique_ptr<Point<T>>, 3>& getVertices() const { return vertices; }
};

#endif // TRIANGLE_HPP