#include <iostream>
#include <cmath>
using namespace std;

class Shape {
protected:
    int x, y;
    string color;
    double borderThickness;

public:
    Shape(int x, int y, string c, double bt)
        : x(x), y(y), color(c), borderThickness(bt) {}

    virtual void draw() {
        cout << "Drawing a generic shape" << endl;
    }

    virtual double calculateArea() {
        return 0;
    }

    virtual double calculatePerimeter() {
        return 0;
    }

    virtual ~Shape() {}
};


class Circle : public Shape {
private:
    double radius;

public:
    Circle(int x, int y, string c, double bt, double r)
        : Shape(x, y, c, bt), radius(r) {}

    void draw() override {
        cout << "Drawing Circle at (" << x << "," << y << ")" << endl;
    }

    double calculateArea() override {
        return M_PI * radius * radius;
    }

    double calculatePerimeter() override {
        return 2 * M_PI * radius;
    }
};


class Rectangle : public Shape {
private:
    double width, height;

public:
    Rectangle(int x, int y, string c, double bt,
              double w, double h)
        : Shape(x, y, c, bt), width(w), height(h) {}

    void draw() override {
        cout << "Drawing Rectangle at (" << x << "," << y << ")" << endl;
    }

    double calculateArea() override {
        return width * height;
    }

    double calculatePerimeter() override {
        return 2 * (width + height);
    }
};


class Triangle : public Shape {
private:
    double a, b, cSide;

public:
    Triangle(int x, int y, string col, double bt,
             double a, double b, double cSide)
        : Shape(x, y, col, bt), a(a), b(b), cSide(cSide) {}

    void draw() override {
        cout << "Drawing Triangle at (" << x << "," << y << ")" << endl;
    }

    double calculateArea() override {
        
        double s = (a + b + cSide) / 2;
        return sqrt(s * (s - a) * (s - b) * (s - cSide));
    }

    double calculatePerimeter() override {
        return a + b + cSide;
    }
};


class Polygon : public Shape {
private:
    int sides;
    double sideLength;

public:
    Polygon(int x, int y, string c, double bt,
            int s, double length)
        : Shape(x, y, c, bt), sides(s), sideLength(length) {}

    void draw() override {
        cout << "Drawing Polygon with " << sides << " sides" << endl;
    }

    double calculateArea() override {
        
        return (sides * sideLength * sideLength) /
               (4 * tan(M_PI / sides));
    }

    double calculatePerimeter() override {
        return sides * sideLength;
    }
};


int main() {
    Shape* s;

    Circle c(0, 0, "Red", 1.5, 5);
    Rectangle r(2, 3, "Blue", 2.0, 4, 6);
    Triangle t(1, 1, "Green", 1.0, 3, 4, 5);
    Polygon p(0, 0, "Yellow", 1.2, 6, 3);

    s = &c;
    s->draw();
    cout << "Area: " << s->calculateArea() << endl;
    cout << "Perimeter: " << s->calculatePerimeter() << endl;

    cout << endl;

    s = &r;
    s->draw();
    cout << "Area: " << s->calculateArea() << endl;
    cout << "Perimeter: " << s->calculatePerimeter() << endl;

    cout << endl;

    s = &t;
    s->draw();
    cout << "Area: " << s->calculateArea() << endl;
    cout << "Perimeter: " << s->calculatePerimeter() << endl;

    cout << endl;

    s = &p;
    s->draw();
    cout << "Area: " << s->calculateArea() << endl;
    cout << "Perimeter: " << s->calculatePerimeter() << endl;

    return 0;
}