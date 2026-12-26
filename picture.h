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

#endif