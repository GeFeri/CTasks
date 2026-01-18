#include <iostream>
#include <conio.h>
#include <vector>
#include "Canvas.h"

int main() {
    canvas c;
    
    // Точка
    std::cout << "Введите информацию о точке (x y r g b): ";
    int x, y, r, g, b;
    std::cin >> x >> y >> r >> g >> b;
    c.add(new point(x, y, RGB(r, g, b)));
    std::cout << "Нажмите любую клавишу для отображения точки..." << std::endl;
    _getch();
    c.show();
    _getch();
    c.clear();
    
    // Отрезок
    std::cout << "Введите информацию об отрезке (x1 y1 x2 y2 r g b): ";
    int x1, y1, x2, y2;
    std::cin >> x1 >> y1 >> x2 >> y2 >> r >> g >> b;
    c.add(new line(x1, y1, x2, y2, RGB(r, g, b)));
    std::cout << "Нажмите любую клавишу для отображения отрезка..." << std::endl;
    _getch();
    c.show();
    _getch();
    c.clear();
    
    // Эллипс (не закрашенный)
    std::cout << "Введите информацию об эллипсе (x1 y1 x2 y2 r g b filled): ";
    std::cin >> x1 >> y1 >> x2 >> y2 >> r >> g >> b;
    int filled;
    std::cin >> filled;
    c.add(new ellipse(x1, y1, x2, y2, RGB(r, g, b), filled));
    std::cout << "Нажмите любую клавишу для отображения эллипса..." << std::endl;
    _getch();
    c.show();
    _getch();
    c.clear();
    
    // Эллипс (закрашенный)
    std::cout << "Введите информацию о закрашенном эллипсе (x1 y1 x2 y2 r g b filled): ";
    std::cin >> x1 >> y1 >> x2 >> y2 >> r >> g >> b >> filled;
    c.add(new ellipse(x1, y1, x2, y2, RGB(r, g, b), filled));
    std::cout << "Нажмите любую клавишу для отображения закрашенного эллипса..." << std::endl;
    _getch();
    c.show();
    _getch();
    c.clear();
    
    // Прямоугольник (не закрашенный)
    std::cout << "Введите информацию о прямоугольнике (x1 y1 x2 y2 r g b filled): ";
    std::cin >> x1 >> y1 >> x2 >> y2 >> r >> g >> b >> filled;
    c.add(new rectangle(x1, y1, x2, y2, RGB(r, g, b), filled));
    std::cout << "Нажмите любую клавишу для отображения прямоугольника..." << std::endl;
    _getch();
    c.show();
    _getch();
    c.clear();
    
    // Прямоугольник (закрашенный)
    std::cout << "Введите информацию о закрашенном прямоугольнике (x1 y1 x2 y2 r g b filled): ";
    std::cin >> x1 >> y1 >> x2 >> y2 >> r >> g >> b >> filled;
    c.add(new rectangle(x1, y1, x2, y2, RGB(r, g, b), filled));
    std::cout << "Нажмите любую клавишу для отображения закрашенного прямоугольника..." << std::endl;
    _getch();
    c.show();
    _getch();
    c.clear();
    
    // Шестигольник (не закрашенный)
    std::cout << "Введите информацию о шестигольнике (6 точек: x1 y1 x2 y2 ... x6 y6 r g b filled): ";
    std::vector<point> hexagon_points;
    for (int i = 0; i < 6; i++) {
        int px, py;
        std::cin >> px >> py;
        hexagon_points.push_back(point(px, py));
    }
    std::cin >> r >> g >> b >> filled;
    c.add(new polygon(hexagon_points, RGB(r, g, b), filled));
    std::cout << "Нажмите любую клавишу для отображения шестигольника..." << std::endl;
    _getch();
    c.show();
    _getch();
    c.clear();
    
    // Шестигольник (не закрашенный) - второй
    std::cout << "Введите информацию о втором шестигольнике (6 точек: x1 y1 x2 y2 ... x6 y6 r g b filled): ";
    std::vector<point> hexagon_points2;
    for (int i = 0; i < 6; i++) {
        int px, py;
        std::cin >> px >> py;
        hexagon_points2.push_back(point(px, py));
    }
    std::cin >> r >> g >> b >> filled;
    c.add(new polygon(hexagon_points2, RGB(r, g, b), filled));
    std::cout << "Нажмите любую клавишу для отображения второго шестигольника..." << std::endl;
    _getch();
    c.show();
    _getch();
    c.clear();
    
    return 0;
}