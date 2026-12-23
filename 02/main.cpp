
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

// КЛАСС POINT

class Point {
private:
    double x, y;

public:
    Point() : x(0), y(0) {
        cout << "[Point] Конструктор\n";
    }

    Point(double x, double y) : x(x), y(y) {
        cout << "[Point] Конструктор с параметрами\n";
    }

    Point(const Point& other) : x(other.x), y(other.y) {
        cout << "[Point] Копирование\n";
    }

    ~Point() {
        cout << "[Point] Деструктор\n";
    }

    void move(double dx, double dy) {
        x += dx;
        y += dy;
    }

    void print() const {
        cout << "(" << x << "; " << y << ")\n";
    }
};

// ЭТАП 2. КЛАСС FIGURE

class Figure {
private:
    Point* marker;

public:
    string name;
    Point center;

    Figure() : marker(new Point(1, 1)),
               name("Безымянная фигура"), center() {
        cout << "[Figure] Конструктор\n";
    }

    Figure(string name, double x, double y)
        : marker(new Point(x + 1, y + 1)),
          name(name), center(x, y) {
        cout << "[Figure] Конструктор с параметрами\n";
    }

    ~Figure() {
        cout << "[Figure] Деструктор\n";
        delete marker;
    }

    void show() const {
        cout << "Фигура: " << name << endl;
        cout << "Центр: ";
        center.print();

        cout << "Маркер: ";
        marker->print();
    }

    void move(double dx, double dy) {
        center.move(dx, dy);
        marker->move(dx, dy);
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "========== ЭТАП 2 ==========\n";

    Figure f1;
    Figure f2("Треугольник", 10, 20);

    cout << "\nПервая фигура:\n";
    f1.show();

    cout << "\nВторая фигура:\n";
    f2.show();

    cout << "\nПеремещение второй фигуры:\n";
    f2.move(5, 5);
    f2.show();

    return 0;
}
