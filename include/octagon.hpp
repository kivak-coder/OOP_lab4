#ifndef OCTAGON_HPP
#define OCTAGON_HPP

#include "figure.hpp"
#include <memory>
#include <array>

template <typename T>
class Octagon : public Figure<T> {
private:
    std::array<std::unique_ptr<Point<T>>, 8> vertices;
    
public:
    Octagon();
    Octagon(const std::array<std::unique_ptr<Point<T>>, 8>& points);
    
    std::unique_ptr<Point<T>> geometricCenter() const override; 
    T area() const override;
    void printVertices(std::ostream& os) const override;
    void readVertices(std::iostream& is) override;  
    
    bool operator==(const Figure<T>& other) const override;
    Octagon& operator=(const Figure<T>& other) override;
    
    Octagon(const Octagon& other);
    Octagon& operator=(const Octagon& other);
    Octagon(Octagon&& other) noexcept;
    Octagon& operator=(Octagon&& other) noexcept;
    
    std::unique_ptr<Figure<T>> clone() const override;
    
    const std::array<std::unique_ptr<Point<T>>, 8>& getVertices() const { return vertices; }
};

#endif // OCTAGON_HPP