#ifndef ARRAY_H
#define ARRAY_H

#include "figure.hpp"
#include <cstddef>
#include <memory>
#include <vector>

template<typename T> 
class Array {
private:
    std::vector<std::shared_ptr<Figure<T>>> array;

public:
    // Добавляем метод size()
    size_t size() const { return array.size(); }
    
    T totalArea() const;
    void remove(size_t index);
    void add(std::shared_ptr<Figure<T>> figure); // Убрать ссылку
    std::shared_ptr<Figure<T>> get(size_t index);
    void printAll() const;
};

#endif // ARRAY_H