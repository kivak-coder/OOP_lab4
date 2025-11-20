#include "../include/triangle.hpp"
#include <cstddef>
#include <memory>


template<typename T>
Triangle<T>::Triangle()  {
    for (auto& ptr : vertices) {
        ptr = std::make_unique<Point<T>>(T{}, T{});
    }
}

template<typename T>
Triangle<T>::Triangle(const std::array<std::unique_ptr<Point<T>>, 3>& points) { 
    for (size_t i = 0; i < 3; ++i) {
        vertices[i] = std::make_unique<Point<T>>(*points[i]);
    }
}

template<typename T>
Triangle<T>& Triangle<T>::operator=(const Triangle& other) {
    if (this != &other) {
        for (size_t i = 0; i < 3; ++i) {
            vertices[i] = std::make_unique<Point<T>>(*other.vertices[i]);
        }
    }
    return *this;
}

template<typename T>
Triangle<T>::Triangle(const Triangle& other) {
    for (size_t i = 0; i < 3; ++i) {
        vertices[i] = std::make_unique<Point<T>>(*other.vertices[i]);
    }
}

template<typename T>
Triangle<T>::Triangle(Triangle&& other) noexcept : vertices(std::move(other.vertices)) {}

template<typename T>
std::unique_ptr<Point<T>> Triangle<T>::geometricCenter() const {
    T centerX = (vertices[0]->getX() + vertices[1]->getX() + vertices[2]->getX()) / T(3); 
    T centerY = (vertices[0]->getY() + vertices[1]->getY() + vertices[2]->getY()) / T(3);
    return std::make_unique<Point<T>>(centerX, centerY);
}

template<typename T>
T Triangle<T>::area() const {
    T x1 = vertices[0]->getX(), y1 = vertices[0]->getY();
    T x2 = vertices[1]->getX(), y2 = vertices[1]->getY();
    T x3 = vertices[2]->getX(), y3 = vertices[2]->getY();
    
    return std::abs((x1*(y2-y3) + x2*(y3-y1) + x3*(y1-y2)) / 2.0);
}

template<typename T>
void Triangle<T>::printVertices(std::ostream& os) const {
    os << "Triangle vertices: ";
    for (const auto& vertex : vertices) {
        os << "(" << vertex->getX() << ", " << vertex->getY() << ") ";
    }
}

template<typename T>
void Triangle<T>::readVertices(std::iostream& is)  {
    for (int i = 0; i < 3; ++i) {
        T x, y;
        is >> x >> y;
        vertices[i] = std::make_unique<Point<T>>(x, y); 
    }
}

template<typename T>
bool Triangle<T>::operator==(const Figure<T>& other) const {
    const Triangle* otherTriangle = dynamic_cast<const Triangle*>(&other);
    if (!otherTriangle) return false;
    int count = 0;
    for (size_t i = 0; i < 3; ++i) {
        if (*vertices[i] == *otherTriangle->vertices[i]) {
            count++;
        }
    }
    if (count == 3) {
        return true;
    }
    return false;
}

template<typename T>
Triangle<T>& Triangle<T>::operator=(const Figure<T>& other) {
    const Triangle* otherTriangle = dynamic_cast<const Triangle*>(&other);
    if (otherTriangle) {
        for (size_t i = 0; i < 3; ++i) {
            this->vertices[i] = std::make_unique<Point<T>>(*otherTriangle->vertices[i]);
        }
    }
    return *this;
}

template<typename T>
Triangle<T>& Triangle<T>::operator=(Triangle&& other) noexcept {
    if (this != &other) {
        vertices = std::move(other.vertices);
    }
    return *this;
}

template<typename T>
std::unique_ptr<Figure<T>> Triangle<T>::clone() const {
    return std::make_unique<Triangle>(*this);
}

template<typename T>
std::ostream& operator<<(std::ostream& os, const Figure<T>& figure) {
            figure.printVertices(os);
            return os;
        }

template<typename T>
std::istream& operator<<(std::istream& is, Figure<T>& figure) {
        figure.readVertices(is);
        return is;
}

template class Triangle<double>;
template class Triangle<float>;
template class Triangle<int>;


