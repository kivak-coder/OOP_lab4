#include "../include/hexagon.hpp"
#include <cstddef>
#include <memory>


template<typename T>
Hexagon<T>::Hexagon()  {
    for (auto& ptr : vertices) {
        ptr = std::make_unique<Point<T>>(T{}, T{});
    }
}

template<typename T>
Hexagon<T>::Hexagon(const std::array<std::unique_ptr<Point<T>>, 6>& points) { 
    for (size_t i = 0; i < 6; ++i) {
        vertices[i] = std::make_unique<Point<T>>(*points[i]);
    }
}

template<typename T>
Hexagon<T>& Hexagon<T>::operator=(const Hexagon& other) {
    if (this != &other) {
        for (size_t i = 0; i < 6; ++i) {
            vertices[i] = std::make_unique<Point<T>>(*other.vertices[i]);
        }
    }
    return *this;
}

template<typename T>
Hexagon<T>::Hexagon(const Hexagon& other) {
    for (size_t i = 0; i < 6; ++i) {
        vertices[i] = std::make_unique<Point<T>>(*other.vertices[i]);
    }
}

template<typename T>
Hexagon<T>::Hexagon(Hexagon<T>&& other) noexcept : vertices(std::move(other.vertices)) {}

template<typename T>
std::unique_ptr<Point<T>> Hexagon<T>::geometricCenter() const {
    T centerX = (vertices[0]->getX() + vertices[1]->getX() + vertices[2]->getX() + vertices[3]->getX() + vertices[4]->getX() + vertices[5]->getX()) / T(6); 
    T centerY = (vertices[0]->getY() + vertices[1]->getY() + vertices[2]->getY() + vertices[3]->getY() + vertices[4]->getY()  + vertices[5]->getY()) / T(6);
    return std::make_unique<Point<T>>(centerX, centerY);
}
template<typename T>
T Hexagon<T>::area() const {
    T x1 = vertices[0]->getX(), y1 = vertices[0]->getY();
    T x2 = vertices[1]->getX(), y2 = vertices[1]->getY();
    T x3 = vertices[2]->getX(), y3 = vertices[2]->getY();
    T x4 = vertices[3]->getX(), y4 = vertices[3]->getY();
    T x5 = vertices[4]->getX(), y5 = vertices[4]->getY();
    T x6 = vertices[5]->getX(), y6 = vertices[5]->getY();

    return std::abs((x1*y2 - x2*y1) + (x2*y3 - x3*y2) + (x3*y4 - x4*y3) + (x4*y5 - x5*y4) + (x5*y6 - x6*y5) + (x6*y1 - x1*y6)) / 2.0; 
}

template<typename T>
void Hexagon<T>::printVertices(std::ostream& os) const {
    os << "Hexagon vertices: ";
    for (const auto& vertex : vertices) {
        os << "(" << vertex->getX() << ", " << vertex->getY() << ") ";
    }
}

template<typename T>
void Hexagon<T>::readVertices(std::iostream& is)  {
    for (int i = 0; i < 6; ++i) {
        T x, y;
        is >> x >> y;
        vertices[i] = std::make_unique<Point<T>>(x, y); 
    }
}

template<typename T>
bool Hexagon<T>::operator==(const Figure<T>& other) const {
    const Hexagon* otherHexagon = dynamic_cast<const Hexagon*>(&other);
    if (!otherHexagon) return false;
    int count = 0;
    for (size_t i = 0; i < 6; ++i) {
        if (*vertices[i] == *otherHexagon->vertices[i]) {
            count++;
        }
    }
    if (count == 6) {
        return true;
    }
    return false;
}

template<typename T>
Hexagon<T>& Hexagon<T>::operator=(const Figure<T>& other) {
    const Hexagon* otherHexagon= dynamic_cast<const Hexagon*>(&other);
    if (otherHexagon) {
        for (size_t i = 0; i < 6; ++i) {
            this->vertices[i] = std::make_unique<Point<T>>(*otherHexagon->vertices[i]);
        }
    }
    return *this;
}

template<typename T>
Hexagon<T>& Hexagon<T>::operator=(Hexagon&& other) noexcept {
    if (this != &other) {
        vertices = std::move(other.vertices);
    }
    return *this;
}

template<typename T>
std::unique_ptr<Figure<T>> Hexagon<T>::clone() const {
    return std::make_unique<Hexagon>(*this);
}

template class Hexagon<double>;
template class Hexagon<float>;
template class Hexagon<int>;