// Roll number: bscs26032
#include "picture.h"
#include "helper.h"
#include <algorithm>


Picture img;

void init_canvas(Picture& p, int w, int h, RGB bg) {
    p.W = std::min(w, 1000);
    p.H = std::min(h, 1000);
    for (int y = 0; y < p.H; ++y) {
        for (int x = 0; x < p.W; ++x) {
            p.pic[y][x][0] = bg.r;
            p.pic[y][x][1] = bg.g;
            p.pic[y][x][2] = bg.b;
        }
    }
}

void set_pixel(Picture& p, int x, int y, RGB c) {
    if (x >= 0 && x < p.W && y >= 0 && y < p.H) {
        p.pic[y][x][0] = c.r;
        p.pic[y][x][1] = c.g;
        p.pic[y][x][2] = c.b;
    }
}

void draw_brush(Picture& p, int cx, int cy, int radius, RGB c) {
    for (int dy = -radius; dy <= radius; ++dy) {
        for (int dx = -radius; dx <= radius; ++dx) {
            if (dx * dx + dy * dy <= radius * radius) {
                set_pixel(p, cx + dx, cy + dy, c);
            }
        }
    }
}

int main() {
    RGB white = {255, 255, 255};
    RGB current_color = {0, 0, 0};
    int brush_size = 4;

    init_canvas(img, 800, 600, white);

    while (display(img, 60)) {
        Position m = get_mouse_pos();

        if (is_mouse_left_down()) {
            draw_brush(img, m.x, m.y, brush_size, current_color);
        }
        if (is_mouse_right_down()) {
            draw_brush(img, m.x, m.y, brush_size + 4, white);
        }

        if (is_key_pressed('C')) init_canvas(img, img.W, img.H, white);
        if (is_key_pressed('1')) current_color = {0, 0, 0};       
        if (is_key_pressed('2')) current_color = {255, 0, 0};     
        if (is_key_pressed('3')) current_color = {0, 180, 0};     
        if (is_key_pressed('4')) current_color = {0, 0, 255};     
    }

    return 0;
}