#include "../include/octagon.hpp"
#include <cstddef>
#include <memory>


template<typename T>
Octagon<T>::Octagon()  {
    for (auto& ptr : vertices) {
        ptr = std::make_unique<Point<T>>(T{}, T{});
    }
}

template<typename T>
Octagon<T>::Octagon(const std::array<std::unique_ptr<Point<T>>, 8>& points) { 
    for (size_t i = 0; i < 8; ++i) {
        vertices[i] = std::make_unique<Point<T>>(*points[i]);
    }
}

template<typename T>
Octagon<T>& Octagon<T>::operator=(const Octagon& other) {
    if (this != &other) {
        for (size_t i = 0; i < 8; ++i) {
            vertices[i] = std::make_unique<Point<T>>(*other.vertices[i]);
        }
    }
    return *this;
}

template<typename T>
Octagon<T>::Octagon(const Octagon& other) {
    for (size_t i = 0; i < 8; ++i) {
        vertices[i] = std::make_unique<Point<T>>(*other.vertices[i]);
    }
}

template<typename T>
Octagon<T>::Octagon(Octagon&& other) noexcept : vertices(std::move(other.vertices)) {}

template<typename T>
std::unique_ptr<Point<T>> Octagon<T>::geometricCenter() const {
    T centerX = (vertices[0]->getX() + vertices[1]->getX() + vertices[2]->getX() + vertices[3]->getX() + vertices[4]->getX() + vertices[5]->getX() + vertices[6]->getX() + vertices[7]->getX()) / T(8); 

    T centerY = (vertices[0]->getY() + vertices[1]->getY() + vertices[2]->getY() + vertices[3]->getY() + vertices[4]->getY()  + vertices[5]->getY() + vertices[6]->getY() + vertices[7]->getY()) / T(8);
    return std::make_unique<Point<T>>(centerX, centerY);
}
template<typename T>
T Octagon<T>::area() const {
    T x1 = vertices[0]->getX(), y1 = vertices[0]->getY();
    T x2 = vertices[1]->getX(), y2 = vertices[1]->getY();
    T x3 = vertices[2]->getX(), y3 = vertices[2]->getY();
    T x4 = vertices[3]->getX(), y4 = vertices[3]->getY();
    T x5 = vertices[4]->getX(), y5 = vertices[4]->getY();
    T x6 = vertices[5]->getX(), y6 = vertices[5]->getY();
    T x7 = vertices[6]->getX(), y7 = vertices[6]->getY();
    T x8 = vertices[7]->getX(), y8 = vertices[7]->getY();

    return std::abs((x1*y2 - x2*y1) + (x2*y3 - x3*y2) + (x3*y4 - x4*y3) + (x4*y5 - x5*y4) + (x5*y6 - x6*y5) + (x6*y7 - x7*y6) + (x7*y8 - x8*y7) + (x8*y1 - x1*y8)) / 2.0;
}

template<typename T>
void Octagon<T>::printVertices(std::ostream& os) const {
    os << "Octagon vertices: ";
    for (const auto& vertex : vertices) {
        os << "(" << vertex->getX() << ", " << vertex->getY() << ") ";
    }
}

template<typename T>
void Octagon<T>::readVertices(std::iostream& is)  {
    for (int i = 0; i < 8; ++i) {
        T x, y;
        is >> x >> y;
        vertices[i] = std::make_unique<Point<T>>(x, y); 
    }
}

template<typename T>
bool Octagon<T>::operator==(const Figure<T>& other) const {
    const Octagon* otherOctagon = dynamic_cast<const Octagon*>(&other);
    if (!otherOctagon) return false;
    int count = 0;
    for (size_t i = 0; i < 8; ++i) {
        if (*vertices[i] == *otherOctagon->vertices[i]) {
            count++;
        }
    }
    if (count == 8) {
        return true;
    }
    return false;
}

template<typename T>
Octagon<T>& Octagon<T>::operator=(const Figure<T>& other) {
    const Octagon* otherOctagon = dynamic_cast<const Octagon*>(&other);
    if (otherOctagon) {
        for (size_t i = 0; i < 8; ++i) {
            this->vertices[i] = std::make_unique<Point<T>>(*otherOctagon->vertices[i]);
        }
    }
    return *this;
}

template<typename T>
Octagon<T>& Octagon<T>::operator=(Octagon&& other) noexcept {
    if (this != &other) {
        vertices = std::move(other.vertices);
    }
    return *this;
}

template<typename T>
std::unique_ptr<Figure<T>> Octagon<T>::clone() const {
    return std::make_unique<Octagon>(*this);
}

template class Octagon<double>;
template class Octagon<float>;
template class Octagon<int>;

