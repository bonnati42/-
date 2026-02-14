#include <iostream>
#include <string>
#include <type_traits>

template<typename T>
void swapValues(T& a, T& b) {
    T temp = std::move(a);
    a = std::move(b);
    b = std::move(temp);
}

template<typename T>
void swapValues(const T& a, const T& b) = delete;

template<typename T>
void demonstrateSwap(T& a, T& b, const std::string& typeName) {
    std::cout << "До обмена (" << typeName << "): a = " << a << ", b = " << b << std::endl;
    swapValues(a, b);
    std::cout << "После обмена (" << typeName << "): a = " << a << ", b = " << b << std::endl;
    std::cout << "------------------------" << std::endl;
}

int main() {
    try {

        int x = 5, y = 10;
        demonstrateSwap(x, y, "int");

        double d1 = 3.14, d2 = 2.718;
        demonstrateSwap(d1, d2, "double");

        std::string s1 = "Hello", s2 = "World";
        demonstrateSwap(s1, s2, "string");

        struct Point {
            int x, y;
            Point(int x = 0, int y = 0) : x(x), y(y) {}
            friend std::ostream& operator<<(std::ostream& os, const Point& p) {
                os << "(" << p.x << ", " << p.y << ")";
                return os;
            }
        };

        Point p1(1, 2), p2(3, 4);
        demonstrateSwap(p1, p2, "Point");


    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }

    return 0;
}