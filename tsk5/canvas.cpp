#include "Canvas.h"

// point
point::point(int x, int y, COLORREF c) : x(x), y(y), color(c) {}

void point::show(HDC hdc) {
    SetPixel(hdc, x, y, color);
}

// line
line::line(int x1, int y1, int x2, int y2, COLORREF c) 
    : start(x1, y1, c), end(x2, y2, c) {}

void line::show(HDC hdc) {
    SelectObject(hdc, GetStockObject(DC_PEN));
    SetDCPenColor(hdc, start.color);
    MoveToEx(hdc, start.x, start.y, NULL);
    LineTo(hdc, end.x, end.y);
}

// ellipse
ellipse::ellipse(int x1, int y1, int x2, int y2, COLORREF c, bool filled) 
    : top_left(x1, y1, c), bottom_right(x2, y2, c), color(c), filled(filled) {}

void ellipse::show(HDC hdc) {
    SelectObject(hdc, GetStockObject(DC_PEN));
    SetDCPenColor(hdc, color);
    
    if (filled) {
        SelectObject(hdc, GetStockObject(DC_BRUSH));
        SetDCBrushColor(hdc, color);
    } else {
        SelectObject(hdc, GetStockObject(NULL_BRUSH));
    }
    
    Ellipse(hdc, top_left.x, top_left.y, bottom_right.x, bottom_right.y);
}

// rectangle
rectangle::rectangle(int x1, int y1, int x2, int y2, COLORREF c, bool filled) 
    : top_left(x1, y1, c), bottom_right(x2, y2, c), color(c), filled(filled) {}

void rectangle::show(HDC hdc) {
    SelectObject(hdc, GetStockObject(DC_PEN));
    SetDCPenColor(hdc, color);
    
    if (filled) {
        SelectObject(hdc, GetStockObject(DC_BRUSH));
        SetDCBrushColor(hdc, color);
    } else {
        SelectObject(hdc, GetStockObject(NULL_BRUSH));
    }
    
    Rectangle(hdc, top_left.x, top_left.y, bottom_right.x, bottom_right.y);
}

// polygon
polygon::polygon(const std::vector<point>& pts, COLORREF c, bool filled) 
    : points(pts), color(c), filled(filled) {}

void polygon::show(HDC hdc) {
    SelectObject(hdc, GetStockObject(DC_PEN));
    SetDCPenColor(hdc, color);
    
    if (filled) {
        SelectObject(hdc, GetStockObject(DC_BRUSH));
        SetDCBrushColor(hdc, color);
    } else {
        SelectObject(hdc, GetStockObject(NULL_BRUSH));
    }
    
    if (!points.empty()) {
        std::vector<POINT> pts;
        for (const auto& p : points) {
            pts.push_back({p.x, p.y});
        }
        Polygon(hdc, pts.data(), pts.size());
    }
}

// canvas
canvas::canvas() {
    hWnd = GetConsoleWindow();
    hdc = GetDC(hWnd);
}

canvas::~canvas() {
    for (auto fig : figures) {
        delete fig;
    }
    ReleaseDC(hWnd, hdc);
}

void canvas::add(shape* s) {
    figures.push_back(s);
}

void canvas::remove(size_t index) {
    if (index < figures.size()) {
        delete figures[index];
        figures.erase(figures.begin() + index);
    }
}

void canvas::clear() {
    for (auto fig : figures) {
        delete fig;
    }
    figures.clear();
}

void canvas::print_info() const {
    std::cout << "Количество фигур: " << figures.size() << std::endl;
    for (size_t i = 0; i < figures.size(); i++) {
        std::cout << "Фигура " << i + 1 << ": ";
        if (dynamic_cast<point*>(figures[i])) {
            std::cout << "Точка";
        } else if (dynamic_cast<line*>(figures[i])) {
            std::cout << "Отрезок";
        } else if (dynamic_cast<ellipse*>(figures[i])) {
            std::cout << "Эллипс";
            if (static_cast<ellipse*>(figures[i])->filled) {
                std::cout << " (закрашенный)";
            } else {
                std::cout << " (не закрашенный)";
            }
        } else if (dynamic_cast<rectangle*>(figures[i])) {
            std::cout << "Прямоугольник";
            if (static_cast<rectangle*>(figures[i])->filled) {
                std::cout << " (закрашенный)";
            } else {
                std::cout << " (не закрашенный)";
            }
        } else if (dynamic_cast<polygon*>(figures[i])) {
            std::cout << "Многоугольник";
            if (static_cast<polygon*>(figures[i])->filled) {
                std::cout << " (закрашенный)";
            } else {
                std::cout << " (не закрашенный)";
            }
        }
        std::cout << std::endl;
    }
}

void canvas::show() {
    for (auto fig : figures) {
        fig->show(hdc);
    }
}