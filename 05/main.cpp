
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

// ======================================
// POINT
// ======================================

class Point {
private:
    double x;
    double y;

public:
    Point() : x(0), y(0) {
        cout << "[Point] Конструктор без параметров\n";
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

    void setCoordinates(double newX, double newY) {
        x = newX;
        y = newY;
    }

    void move(double dx, double dy) {
        x += dx;
        y += dy;
    }

    void print() const {
        cout << "(" << x << "; " << y << ")\n";
    }
};

// ======================================
// FIGURE
// ======================================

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
          scale(1),
          name("Безымянная фигура"),
          center() {
        cout << "[Figure] Конструктор без параметров\n";
    }

    Figure(string name, double x, double y)
        : marker(new Point(x + 1, y + 1)),
          scale(1),
          name(name),
          center(x, y) {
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

    // Виртуальный деструктор
    virtual ~Figure() {
        cout << "[Figure] Виртуальный деструктор\n";
        delete marker;
    }

    // Намеренно НЕ virtual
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

// ======================================
// CIRCLE
// ======================================

class Circle : public Figure {
private:
    double radius;

public:
    Circle() : Figure(), radius(1) {
        cout << "[Circle] Конструктор без параметров\n";
    }

    Circle(string name, double x, double y, double radius)
        : Figure(name, x, y), radius(radius) {
        cout << "[Circle] Конструктор с параметрами\n";
    }

    Circle(const Circle& other)
        : Figure(other), radius(other.radius) {
        cout << "[Circle] Конструктор копирования\n";
    }

    ~Circle() {
        cout << "[Circle] Деструктор\n";
    }

    // Скрывает одноимённый метод родителя
    void show() const {
        cout << "Круг: " << name << endl;
        cout << "Радиус: " << radius << endl;
        cout << "Масштаб: " << scale << endl;

        cout << "Центр: ";
        center.print();
    }

    void setRadius(double newRadius) {
        radius = newRadius;
    }

    void changeScale(double newScale) {
        scale = newScale;
    }
};

// ======================================
// MAIN
// ======================================

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "========== 1. КОНСТРУКТОРЫ ==========\n";

    Point p1;
    Point p2(10, 20);
    Point p3(p2);

    Figure f1;
    Figure f2("Треугольник", 5, 10);

    Circle c1;
    Circle c2("Красный круг", 10, 15, 5);

    cout << "\n========== 2. ВЫВОД ОБЪЕКТОВ ==========\n";

    p2.print();
    f2.show();
    c2.show();

    cout << "\n========== 3. ПЕРЕМЕЩЕНИЕ ==========\n";

    f2.move(5, 5);
    f2.show();

    cout << "\n========== 4. МОДИФИКАТОРЫ ДОСТУПА ==========\n";

    Figure accessFigure;
    accessFigure.name = "Доступное имя";
    accessFigure.center.setCoordinates(20, 30);

    accessFigure.show();

    // private marker напрямую недоступен
    // protected scale доступен внутри Figure и Circle

    cout << "\n========== 5. КОПИРОВАНИЕ ==========\n";

    Figure copiedFigure = f2;
    copiedFigure.show();

    cout << "\n========== 6. ОПЕРАТОР ПРИСВАИВАНИЯ ==========\n";

    Figure assignedFigure;
    assignedFigure = f2;
    assignedFigure.show();

    cout << "\n========== 7. УКАЗАТЕЛИ ==========\n";

    Figure* pointer1 = &f2;
    Figure* pointer2 = pointer1;

    cout << "Первый указатель:\n";
    pointer1->show();

    cout << "Второй указатель:\n";
    pointer2->show();

    cout << "\n========== 8. ДИНАМИЧЕСКИЕ ОБЪЕКТЫ ==========\n";

    Figure* dynamicFigure = new Figure("Динамическая фигура", 3, 4);
    dynamicFigure->show();

    delete dynamicFigure;
    dynamicFigure = nullptr;

    cout << "\n========== 9. НАСЛЕДОВАНИЕ ==========\n";

    Circle inheritedCircle("Наследник", 10, 10, 7);
    inheritedCircle.show();

    inheritedCircle.changeScale(2);

    cout << "\nВызов метода родителя:\n";
    inheritedCircle.Figure::show();

    cout << "\n========== 10. УКАЗАТЕЛЬ НА РОДИТЕЛЯ ==========\n";

    Circle originalCircle("Оригинальный круг", 5, 5, 12);

    Figure* basePointer = &originalCircle;

    // Вызывается Figure::show(), потому что метод не virtual
    basePointer->show();

    cout << "\nВызов через объект Circle:\n";
    originalCircle.show();

    cout << "\n========== 11. СРЕЗКА ОБЪЕКТОВ ==========\n";

    Figure slicedFigure = originalCircle;

    // В slicedFigure хранится только часть Figure
    slicedFigure.show();

    cout << "\nОригинальный Circle:\n";
    originalCircle.show();

    cout << "\n========== 12. ССЫЛКА НА РОДИТЕЛЯ ==========\n";

    Figure& baseReference = originalCircle;

    // Ссылка не создаёт копию объекта
    baseReference.show();

    cout << "\n========== 13. ДИНАМИЧЕСКОЕ НАСЛЕДОВАНИЕ ==========\n";

    Figure* dynamicCircle = new Circle("Динамический круг", 8, 8, 4);

    dynamicCircle->show();

    // Виртуальный деструктор позволяет корректно уничтожить Circle
    delete dynamicCircle;
    dynamicCircle = nullptr;

    cout << "\n========== КОНЕЦ ПРОГРАММЫ ==========\n";

    return 0;
}
