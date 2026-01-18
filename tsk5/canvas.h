#ifndef CANVAS_H
#define CANVAS_H

#include <vector>
#include <iostream>
#include <windows.h>

class shape {
public:
    virtual void show(HDC hdc) = 0;
    virtual ~shape() = default;
};

class point : public shape {
public:
    int x, y;
    COLORREF color;
    
    point(int x, int y, COLORREF c = RGB(255, 255, 255));
    void show(HDC hdc) override;
};

class line : public shape {
public:
    point start;
    point end;
    
    line(int x1, int y1, int x2, int y2, COLORREF c = RGB(255, 255, 255));
    void show(HDC hdc) override;
};

class ellipse : public shape {
public:
    point top_left;
    point bottom_right;
    COLORREF color;
    bool filled;
    
    ellipse(int x1, int y1, int x2, int y2, COLORREF c, bool filled = false);
    void show(HDC hdc) override;
};

class rectangle : public shape {
public:
    point top_left;
    point bottom_right;
    COLORREF color;
    bool filled;
    
    rectangle(int x1, int y1, int x2, int y2, COLORREF c, bool filled = false);
    void show(HDC hdc) override;
};

class polygon : public shape {
public:
    std::vector<point> points;
    COLORREF color;
    bool filled;
    
    polygon(const std::vector<point>& pts, COLORREF c, bool filled = false);
    void show(HDC hdc) override;
};

class canvas {
private:
    std::vector<shape*> figures;
    HWND hWnd;
    HDC hdc;
    
public:
    canvas();
    ~canvas();
    
    void add(shape* s);
    void remove(size_t index);
    void clear();
    void print_info() const;
    void show();
};

#endif