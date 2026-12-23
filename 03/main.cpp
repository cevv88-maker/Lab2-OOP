
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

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
        cout << "[Point] Конструктор копирования\n";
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

// ЭТАП 3. FIGURE С КОПИРОВАНИЕМ

class Figure {
private:
    Point* marker;

protected:
    double scale;

public:
    string name;
    Point center;

    Figure()
        : marker(new Point(1, 1)),
          scale(1), name("Безымянная фигура"), center() {
        cout << "[Figure] Конструктор\n";
    }

    Figure(string name, double x, double y)
        : marker(new Point(x + 1, y + 1)),
          scale(1), name(name), center(x, y) {
        cout << "[Figure] Конструктор с параметрами\n";
    }

    // Глубокое копирование
    Figure(const Figure& other)
        : marker(new Point(*other.marker)),
          scale(other.scale),
          name(other.name),
          center(other.center) {
        cout << "[Figure] Конструктор копирования\n";
    }

    // Оператор присваивания
    Figure& operator=(const Figure& other) {
        cout << "[Figure] Оператор присваивания\n";

        if (this != &other) {
            name = other.name;
            center = other.center;
            scale = other.scale;

            delete marker;
            marker = new Point(*other.marker);
        }

        return *this;
    }

    ~Figure() {
        cout << "[Figure] Деструктор\n";
        delete marker;
    }

    void show() const {
        cout << "Фигура: " << name << endl;
        cout << "Масштаб: " << scale << endl;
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

    cout << "========== ЭТАП 3 ==========\n";

    Figure first("Первая фигура", 10, 20);

    cout << "\nКопирование объекта:\n";
    Figure second = first;

    cout << "\nПрисваивание объектов:\n";
    Figure third;
    third = first;

    cout << "\nИсходный объект:\n";
    first.show();

    cout << "\nКопия:\n";
    second.show();

    cout << "\nПрисвоенный объект:\n";
    third.show();

    return 0;
}
