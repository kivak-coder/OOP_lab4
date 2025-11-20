#ifndef HEXAGON_HPP
#define HEXAGON_HPP

#include "figure.hpp"
#include <memory>
#include <array>

template <typename T>
class Hexagon : public Figure<T> {
private:
    std::array<std::unique_ptr<Point<T>>, 6> vertices;
    
public:
    Hexagon();
    Hexagon(const std::array<std::unique_ptr<Point<T>>, 6>& points);
    
    std::unique_ptr<Point<T>> geometricCenter() const override; 
    T area() const override;
    void printVertices(std::ostream& os) const override;
    void readVertices(std::iostream& is) override;  
    
    bool operator==(const Figure<T>& other) const override;
    Hexagon& operator=(const Figure<T>& other) override;
    
    Hexagon(const Hexagon& other);
    Hexagon& operator=(const Hexagon& other);
    Hexagon(Hexagon&& other) noexcept;
    Hexagon& operator=(Hexagon&& other) noexcept;
    
    std::unique_ptr<Figure<T>> clone() const override;
    
    const std::array<std::unique_ptr<Point<T>>, 6>& getVertices() const { return vertices; }
};

#endif // HEXAGON_HPP