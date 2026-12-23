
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
          scale(1), name("Фигура"), center() {
        cout << "[Figure] Конструктор\n";
    }

    Figure(string name, double x, double y)
        : marker(new Point(x + 1, y + 1)),
          scale(1), name(name), center(x, y) {
        cout << "[Figure] Конструктор с параметрами\n";
    }

    Figure(const Figure& other)
        : marker(new Point(*other.marker)),
          scale(other.scale),
          name(other.name),
          center(other.center) {
        cout << "[Figure] Копирование\n";
    }

    Figure& operator=(const Figure& other) {
        cout << "[Figure] Присваивание\n";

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

// ЭТАП 4. НАСЛЕДОВАНИЕ

class Circle : public Figure {
private:
    double radius;

public:
    Circle() : Figure(), radius(1) {
        cout << "[Circle] Конструктор\n";
    }

    Circle(string name, double x, double y, double radius)
        : Figure(name, x, y), radius(radius) {
        cout << "[Circle] Конструктор с параметрами\n";
    }

    ~Circle() {
        cout << "[Circle] Деструктор\n";
    }

    // Одноимённый метод скрывает Figure::show()
    void show() const {
        cout << "Круг: " << name << endl;
        cout << "Радиус: " << radius << endl;
        cout << "Центр: ";
        center.print();
    }

    void setRadius(double newRadius) {
        radius = newRadius;
    }

    // Доступ к protected-полю родителя
    void changeScale(double newScale) {
        scale = newScale;
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "========== ЭТАП 4 ==========\n";

    Figure figure("Обычная фигура", 10, 20);
    Circle circle("Мой круг", 5, 5, 10);

    cout << "\nОбычная фигура:\n";
    figure.show();

    cout << "\nДочерний объект Circle:\n";
    circle.show();

    cout << "\nИзменение радиуса:\n";
    circle.setRadius(15);
    circle.show();

    cout << "\nИзменение масштаба через Circle:\n";
    circle.changeScale(2);
    circle.Figure::show();

    return 0;
}
