#include "../include/array.hpp"
#include <iostream>
#include <memory>

template<typename T> 
void Array<T>::add(std::shared_ptr<Figure<T>> figure) { 
    array.push_back(figure);
}

template<typename T> 
void Array<T>::printAll() const {
    for (size_t i = 0; i < array.size(); ++i) {
        array[i]->printVertices(std::cout); 
        auto center = array[i]->geometricCenter();
        std::cout << " | Center: (" << center->getX() << ", " << center->getY() 
                  << ") | Area: " << array[i]->area() << std::endl;
    }
}

template<typename T> 
T Array<T>::totalArea() const {
    T total = 0;
    for (size_t i = 0; i < array.size(); ++i) {
        total += array[i]->area(); 
    }
    return total;
}

template<typename T>
void Array<T>::remove(size_t index) {
    if (index < array.size()) {
        array.erase(array.begin() + index);
    }
}

template<typename T> 
std::shared_ptr<Figure<T>> Array<T>::get(size_t index) {
    if (index < array.size()) {
        return array[index];
    }
    return nullptr;
}

template class Array<double>;
template class Array<float>;
template class Array<int>;