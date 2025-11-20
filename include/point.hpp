#ifndef POINT_HPP_
#define POINT_HPP_

#include <utility>
#include <array>


template<typename T>

class Point {
    public:

        ~Point() = default;

        Point() : x(T{}), y(T{}) {}; // гдето как то добавить проверку на то что тип скалярный
        Point(const std::array<T, 2> & arr): x(arr[0]), y(arr[1]) {};
        Point(const std::pair<T, T> & pair) : x(pair.first), y(pair.second) {};
        Point(T x, T y) : x(x), y(y) {};

        T getX() const noexcept {return x;};
        T getY() const noexcept {return y;};

        void setX(T xVal) {x = xVal; }
        void setY(T yVal) {y = yVal; }

        bool operator==(const Point<T>& other) const {
            if (this->x == other.x && this->y == other.y) {
                return true;
            }
            return false;
        };

    private:
        T x, y;

};

#endif // POINT_HPP