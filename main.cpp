#include "include/triangle.hpp"
#include "include/octagon.hpp"
#include "include/hexagon.hpp"
#include "include/array.hpp"
#include <cmath>
#include <iostream>
#include <memory>
#include <limits>

using namespace std;

// Функция для создания правильного треугольника
shared_ptr<Figure<double>> createRegularTriangle() {
    cout << "Enter center coordinates (x y) and base length for isosceles triangle:\n";
    double centerX, centerY, base;
    cin >> centerX >> centerY >> base;
    
    // Создаем равнобедренный треугольник
    double height = base * 0.866; // высота равностороннего треугольника
    array<unique_ptr<Point<double>>, 3> points = {
        make_unique<Point<double>>(centerX, centerY + height/2),
        make_unique<Point<double>>(centerX - base/2, centerY - height/2),
        make_unique<Point<double>>(centerX + base/2, centerY - height/2)
    };
    
    return make_shared<Triangle<double>>(points);
}

// Функция для создания правильного шестиугольника
shared_ptr<Figure<double>> createRegularHexagon() {
    cout << "Enter center coordinates (x y) and radius for hexagon:\n";
    double centerX, centerY, radius;
    cin >> centerX >> centerY >> radius;
    
    array<unique_ptr<Point<double>>, 6> points;
    for (int i = 0; i < 6; ++i) {
        double angle = 2 * M_PI * i / 6;
        double x = centerX + radius * cos(angle);
        double y = centerY + radius * sin(angle);
        points[i] = make_unique<Point<double>>(x, y);
    }
    
    return make_shared<Hexagon<double>>(points);
}

// Функция для создания правильного восьмиугольника
shared_ptr<Figure<double>> createRegularOctagon() {
    cout << "Enter center coordinates (x y) and radius for octagon:\n";
    double centerX, centerY, radius;
    cin >> centerX >> centerY >> radius;
    
    array<unique_ptr<Point<double>>, 8> points;
    for (int i = 0; i < 8; ++i) {
        double angle = 2 * M_PI * i / 8;
        double x = centerX + radius * cos(angle);
        double y = centerY + radius * sin(angle);
        points[i] = make_unique<Point<double>>(x, y);
    }
    
    return make_shared<Octagon<double>>(points);
}

int main() {
    Array<double> figures; // Хранит shared_ptr<Figure<double>>
    int choice;
    
    do {
        cout << "\n=== Figure Management System ===\n";
        cout << "1. Add Triangle\n";
        cout << "2. Add Hexagon\n";
        cout << "3. Add Octagon\n";
        cout << "4. Print all figures info\n";
        cout << "5. Calculate total area\n";
        cout << "6. Remove figure by index\n";
        cout << "7. Get figure by index\n";
        cout << "8. Show array size\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        switch (choice) {
            case 1: {
                try {
                    auto figure = createRegularTriangle();
                    figures.add(figure);
                    cout << "Triangle added successfully!\n";
                } catch (const exception& e) {
                    cout << "Error adding triangle: " << e.what() << "\n";
                }
                break;
            }
            case 2: {
                try {
                    auto figure = createRegularHexagon();
                    figures.add(figure);
                    cout << "Hexagon added successfully!\n";
                } catch (const exception& e) {
                    cout << "Error adding hexagon: " << e.what() << "\n";
                }
                break;
            }
            case 3: {
                try {
                    auto figure = createRegularOctagon();
                    figures.add(figure);
                    cout << "Octagon added successfully!\n";
                } catch (const exception& e) {
                    cout << "Error adding octagon: " << e.what() << "\n";
                }
                break;
            }
            case 4: {
                if (figures.size() == 0) {
                    cout << "Array is empty.\n";
                } else {
                    cout << "\n=== All Figures ===\n";
                    figures.printAll();
                }
                break;
            }
            case 5: {
                if (figures.size() == 0) {
                    cout << "No figures in the array.\n";
                } else {
                    double totalArea = figures.totalArea();
                    cout << "Total area of all figures: " << totalArea << "\n";
                }
                break;
            }
            case 6: {
                if (figures.size() == 0) {
                    cout << "No figures to remove.\n";
                } else {
                    size_t index;
                    cout << "Enter index to remove (0-" << figures.size()-1 << "): ";
                    if (cin >> index) {
                        if (index < figures.size()) {
                            figures.remove(index);
                            cout << "Figure removed successfully!\n";
                        } else {
                            cout << "Invalid index!\n";
                        }
                    } else {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid input!\n";
                    }
                }
                break;
            }
            case 7: {
                if (figures.size() == 0) {
                    cout << "No figures in the array.\n";
                } else {
                    size_t index;
                    cout << "Enter index to get (0-" << figures.size()-1 << "): ";
                    if (cin >> index && index < figures.size()) {
                        auto figure = figures.get(index);
                        cout << "Figure at index " << index << ":\n";
                        figure->printVertices(cout);
                        cout << "\nArea: " << figure->area() << "\n";
                        auto center = figure->geometricCenter();
                        cout << "Geometric center: (" << center->getX() << ", " << center->getY() << ")\n";
                    } else {
                        cout << "Invalid index!\n";
                    }
                }
                break;
            }
            case 8: {
                cout << "Array size: " << figures.size() << " figures\n";
                break;
            }
            case 9: {
                cout << "Goodbye!\n";
                break;
            }
            default: {
                cout << "Invalid option. Please try again.\n";
                break;
            }
        }
        
        // Очистка буфера ввода
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
    } while (choice != 9);
    
    return 0;
}