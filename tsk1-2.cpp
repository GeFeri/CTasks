#include <iostream>
#include <stdexcept>

class Point2D {
protected:
    int x, y;
public:
    Point2D(int x_val, int y_val) : x(x_val), y(y_val) {}

    void displayXY() const {
        std::cout << "x: " << x << ", y: " << y;
    }

    int getX() const { return x; }
    int getY() const { return y; }
};

class Z {
protected:
    int z;
public:
    Z(int z_val) : z(z_val) {}

    void displayZ() const {
        std::cout << ", z: " << z;
    }

    int getZ() const { return z; }
};

class Point3D : public Point2D, public Z {
public:
    Point3D(int x_val, int y_val, int z_val) : Point2D(x_val, y_val), Z(z_val) {}

    void display() const {
        Point2D::displayXY();
        displayZ();
        std::cout << std::endl;
    }
};

class H {
protected:
    double h;
public:
    H(double h_val) {
        if(h_val == 0) {
            throw std::invalid_argument("h не может быть нулем");
        }
        h = h_val;
    }

    void displayH() const {
        std::cout << ", h: " << h;
    }

    double getH() const { return h; }
};

class Point3Dh : public Point2D, public Z, public H {
public:
    Point3Dh(double x_val, double y_val, double z_val, double h_val) 
        : Point2D(static_cast<int>(x_val), static_cast<int>(y_val)), 
          Z(static_cast<int>(z_val)), H(h_val) {}

    void display() const {
        std::cout << "Однородные координаты - x: " << x << ", y: " << y 
             << ", z: " << z;
        displayH();
        std::cout << std::endl;
        std::cout << "Реальные координаты: (" << getX_real() << ", " 
             << getY_real() << ", " << getZ_real() << ")" << std::endl;
    }

    double getX_real() const { return static_cast<double>(x) / h; }
    double getY_real() const { return static_cast<double>(y) / h; }
    double getZ_real() const { return static_cast<double>(z) / h; }
};

int main() {
    std::cout << "Задание 1 - 3D точки:" << std::endl;

    Point3D p1(1, 2, 3);
    Point3D p2(-5, 10, 0);
    Point3D p3(100, -50, 75);

    std::cout << "Точка 1: ";
    p1.display();

    std::cout << "Точка 2: ";
    p2.display();

    std::cout << "Точка 3: ";
    p3.display();

    std::cout << "\nЗадание 2 - 3D точки в однородных координатах:" << std::endl;

    try {
        Point3Dh hp1(4.0, 8.0, 12.0, 2.0);
        Point3Dh hp2(10.0, -5.0, 15.0, 5.0);
        Point3Dh hp3(0.0, 0.0, 0.0, 1.0);

        std::cout << "Точка 1: ";
        hp1.display();

        std::cout << "Точка 2: ";
        hp2.display();

        std::cout << "Точка 3: ";
        hp3.display();

    } catch (const std::invalid_argument& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }

    return 0;
}