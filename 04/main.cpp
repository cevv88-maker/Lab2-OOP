#include <iostream>
#include <string>

using namespace std;

// ==================== CLASS POINT ====================

class Point {
private:
    double x;
    double y;

public:
    // Конструктор без параметров
    Point() : x(0), y(0) {
        cout << "[Point] Constructor without parameters\n";
    }

    // Конструктор с параметрами
    Point(double x, double y) : x(x), y(y) {
        cout << "[Point] Parameterized constructor\n";
    }

    // Конструктор копирования
    Point(const Point& other) : x(other.x), y(other.y) {
        cout << "[Point] Copy constructor\n";
    }

    // Деструктор
    ~Point() {
        cout << "[Point] Destructor\n";
    }

    // Изменение координат
    void setCoordinates(double newX, double newY) {
        x = newX;
        y = newY;
    }

    // Перемещение точки на заданное смещение
    void move(double dx, double dy) {
        x += dx;
        y += dy;
    }

    // Вывод координат
    void print() const {
        cout << "(" << x << ", " << y << ")";
    }
};

// ==================== CLASS FIGURE ====================

class Figure {
private:
    // Композиция через указатель
    Point* marker;

protected:
    // Защищённое поле
    double scale;

public:
    // Открытые поля
    string name;
    Point center;

    // Конструктор без параметров
    Figure()
        : marker(new Point()),
        scale(1),
        name("Figure"),
        center() {
        cout << "[Figure] Constructor without parameters\n";
    }

    // Конструктор с параметрами
    Figure(string name, double x, double y)
        : marker(new Point(x + 1, y + 1)),
        scale(1),
        name(name),
        center(x, y) {
        cout << "[Figure] Parameterized constructor\n";
    }

    // Конструктор копирования
    Figure(const Figure& other)
        : marker(new Point(*other.marker)),
        scale(other.scale),
        name(other.name),
        center(other.center) {
        cout << "[Figure] Copy constructor\n";
    }

    // Виртуальный деструктор
    virtual ~Figure() {
        cout << "[Figure] Destructor: " << name << "\n";
        cout << "[Figure] Deleting dynamic Point\n";

        delete marker;
        marker = nullptr;
    }

    // Оператор присваивания
    Figure& operator=(const Figure& other) {
        cout << "[Figure] Assignment operator\n";

        if (this != &other) {
            name = other.name;
            scale = other.scale;
            center = other.center;

            delete marker;
            marker = new Point(*other.marker);
        }

        return *this;
    }

    // Вывод информации о фигуре
    void show() const {
        cout << "Figure: " << name << "\n";

        cout << "Center: ";
        center.print();

        cout << "\nDynamic marker: ";
        marker->print();

        cout << "\nScale: " << scale << "\n";
    }

    // Перемещение центра фигуры
    void move(double dx, double dy) {
        center.move(dx, dy);

        cout << "[Figure] Move method called\n";
    }

    // Изменение масштаба
    void setScale(double newScale) {
        scale = newScale;

        cout << "[Figure] Scale changed\n";
    }
};

// ==================== CLASS CIRCLE ====================

class Circle : public Figure {
private:
    double radius;

public:
    // Конструктор без параметров
    Circle() : Figure(), radius(1) {
        name = "Circle";

        cout << "[Circle] Constructor without parameters\n";
    }

    // Конструктор с параметрами
    Circle(double x, double y, double radius)
        : Figure("Circle", x, y), radius(radius) {
        cout << "[Circle] Parameterized constructor\n";
    }

    // Конструктор копирования
    Circle(const Circle& other)
        : Figure(other), radius(other.radius) {
        cout << "[Circle] Copy constructor\n";
    }

    // Деструктор
    ~Circle() {
        cout << "[Circle] Destructor\n";
    }

    // Метод с таким же именем, как у базового класса
    // Скрывает метод Figure::show(), так как он не virtual
    void show() const {
        cout << "[Circle] Circle show method\n";

        // Вызов метода базового класса
        Figure::show();

        cout << "Radius: " << radius << "\n";
    }

    // Изменение радиуса
    void setRadius(double newRadius) {
        radius = newRadius;

        cout << "[Circle] Radius changed\n";
    }

    // Демонстрация доступа к protected-полю
    void changeScale(double newScale) {
        scale = newScale;

        cout << "[Circle] Protected scale changed\n";
    }
};

// ==================== MAIN ====================

int main() {

    cout << "\n========== 1. POINT CONSTRUCTORS ==========\n";

    // Конструктор без параметров
    Point p1;

    // Конструктор с параметрами
    Point p2(5, 10);

    // Конструктор копирования
    Point p3(p2);

    p1.print();
    cout << "\n";

    p2.print();
    cout << "\n";

    p3.print();
    cout << "\n";


    cout << "\n========== 2. FIGURE CONSTRUCTORS ==========\n";

    Figure f1;
    Figure f2("Square", 5, 5);
    Figure f3(f2);

    cout << "\nFirst figure:\n";
    f1.show();

    cout << "\nSecond figure:\n";
    f2.show();

    cout << "\nCopied figure:\n";
    f3.show();


    cout << "\n========== 3. CIRCLE CONSTRUCTORS ==========\n";

    Circle c1;
    Circle c2(3, 4, 7);
    Circle c3(c2);

    cout << "\nFirst circle:\n";
    c1.show();

    cout << "\nSecond circle:\n";
    c2.show();

    cout << "\nCopied circle:\n";
    c3.show();


    cout << "\n========== 4. ACCESS MODIFIERS ==========\n";

    Figure accessFigure;

    // public: доступ из main разрешён
    accessFigure.name = "Accessible name";

    // protected: изменение через открытый метод
    accessFigure.setScale(2);

    cout << "Public attribute: " << accessFigure.name << "\n";

    // private и protected недоступны напрямую из main
    // accessFigure.marker;
    // accessFigure.scale;

    Circle accessCircle;

    // Потомок может обращаться к protected-полю
    accessCircle.changeScale(3);

    accessCircle.show();


    cout << "\n========== 5. OBJECT ASSIGNMENT ==========\n";

    Figure first("First", 1, 1);
    Figure second("Second", 10, 10);

    cout << "\nBefore assignment:\n";
    first.show();
    second.show();

    cout << "\nCopying first into second:\n";
    second = first;

    cout << "\nChanging first:\n";
    first.move(100, 100);

    cout << "\nAfter changing first:\n";
    first.show();
    second.show();


    return 0;
}
