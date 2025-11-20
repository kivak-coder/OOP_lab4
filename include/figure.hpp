#ifndef FIGURE_HPP
#define FIGURE_HPP

#include "point.hpp"
#include <istream>
#include <memory>
#include <ostream>
#include <concepts>

template <typename T>
concept Number = (std::integral<T> || std::floating_point<T>);

template<typename T> 

class Figure {
    public:
        virtual ~Figure() = default;

        virtual std::unique_ptr<Point<T>> geometricCenter() const = 0;
        virtual void printVertices(std::ostream& os) const = 0;
        virtual void readVertices(std::iostream& io) = 0;

        virtual bool operator==(const Figure<T>& other) const = 0;
        virtual Figure& operator=(const Figure<T>& other) = 0;

        virtual T area() const = 0;
        operator double() const {return area(); };

        virtual std::unique_ptr<Figure<T>> clone() const = 0;

};
#endif // FIGURE_HPP
