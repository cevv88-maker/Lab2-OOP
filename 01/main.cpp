
#include <iostream>
#include <windows.h>

using namespace std;

// ЭТАП 1. КЛАСС POINT

class Point {
private:
    double x;
    double y;

public:
    // Конструктор без параметров
    Point() {
        x = 0;
        y = 0;
        cout << "Создана точка без параметров\n";
    }

    // Конструктор с параметрами
    Point(double x, double y) {
        this->x = x;
        this->y = y;
        cout << "Создана точка с координатами\n";
    }

    // Конструктор копирования
    Point(const Point& other) {
        x = other.x;
        y = other.y;
        cout << "Точка скопирована\n";
    }

    // Деструктор
    ~Point() {
        cout << "Точка уничтожена\n";
    }

    // Изменение координат
    void setCoordinates(double newX, double newY) {
        x = newX;
        y = newY;
    }

    // Перемещение точки
    void move(double dx, double dy) {
        x += dx;
        y += dy;
    }

    // Вывод координат
    void print() const {
        cout << "Координаты: (" << x << "; " << y << ")\n";
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "========== ЭТАП 1 ==========\n";

    Point p1;
    Point p2(10, 20);
    Point p3(p2);

    cout << "\nИсходная точка:\n";
    p2.print();

    cout << "\nКопия точки:\n";
    p3.print();

    cout << "\nПеремещение:\n";
    p2.move(5, 5);
    p2.print();

    return 0;
}
