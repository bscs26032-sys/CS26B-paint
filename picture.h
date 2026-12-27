// Roll number: bscs26032
#ifndef PICTURE_H
#define PICTURE_H

#include <string>

struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

struct RGB {
    unsigned char r, g, b;
};

void init_canvas(Picture& img, int w, int h, RGB bg);
void set_pixel(Picture& img, int x, int y, RGB c);
void draw_brush(Picture& img, int x, int y, int radius, RGB c);

bool load_bmp(Picture& img, const std::string& filename);
bool save_bmp(const Picture& img, const std::string& filename);

void grey(Picture& img);
void red(Picture& img);
void tint(Picture& img, int dr, int dg, int db);
void mirror(Picture& img, bool horizontal);
void crop(Picture& img, int x1, int y1, int x2, int y2);
void border(Picture& img, int thickness, RGB c);
void frame(Picture& img, int thickness, RGB outer, RGB inner);
void stretch(Picture& img, int newW, int newH);
void scale(Picture& img, float factor);

#endif