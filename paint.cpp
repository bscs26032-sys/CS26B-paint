// Roll number: bscs26032
#include "picture.h"
#include "helper.h"
#include <algorithm>
#include <fstream>
#include <iostream>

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


bool load_bmp(Picture& p, const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        std::cout << "File nahi mili: " << filename << "\n";
        return false;
    }

    unsigned char header[54];
    file.read(reinterpret_cast<char*>(header), 54);
    if (header[0] != 'B' || header[1] != 'M') return false;

    int offset = *reinterpret_cast<int*>(&header[10]);
    int width  = *reinterpret_cast<int*>(&header[18]);
    int height = *reinterpret_cast<int*>(&header[22]);
    short bpp  = *reinterpret_cast<short*>(&header[28]);

    if (bpp != 24 || width <= 0 || height == 0) return false;

    bool bottom_up = height > 0;
    if (height < 0) height = -height;

    p.W = std::min(width, 1000);
    p.H = std::min(height, 1000);

    int row_padded = (width * 3 + 3) & (~3);
    unsigned char* row_data = new unsigned char[row_padded];

    file.seekg(offset, std::ios::beg);
    for (int i = 0; i < height; ++i) {
        file.read(reinterpret_cast<char*>(row_data), row_padded);
        int y = bottom_up ? (height - 1 - i) : i;
        if (y >= 0 && y < p.H) {
            for (int x = 0; x < p.W; ++x) {
                p.pic[y][x][2] = row_data[x * 3 + 0]; // B
                p.pic[y][x][1] = row_data[x * 3 + 1]; // G
                p.pic[y][x][0] = row_data[x * 3 + 2]; // R
            }
        }
    }

    delete[] row_data;
    std::cout << "Loaded: " << filename << "\n";
    return true;
}


bool save_bmp(const Picture& p, const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) return false;

    int row_padded = (p.W * 3 + 3) & (~3);
    int image_size = row_padded * p.H;
    int file_size = 54 + image_size;

    unsigned char header[54] = {0};
    header[0] = 'B';
    header[1] = 'M';
    *reinterpret_cast<int*>(&header[2])  = file_size;
    *reinterpret_cast<int*>(&header[10]) = 54;
    *reinterpret_cast<int*>(&header[14]) = 40;
    *reinterpret_cast<int*>(&header[18]) = p.W;
    *reinterpret_cast<int*>(&header[22]) = p.H;
    *reinterpret_cast<short*>(&header[26]) = 1;
    *reinterpret_cast<short*>(&header[28]) = 24;
    *reinterpret_cast<int*>(&header[34]) = image_size;

    file.write(reinterpret_cast<char*>(header), 54);

    unsigned char* row_data = new unsigned char[row_padded]();
    for (int y = p.H - 1; y >= 0; --y) {
        for (int x = 0; x < p.W; ++x) {
            row_data[x * 3 + 0] = p.pic[y][x][2]; // B
            row_data[x * 3 + 1] = p.pic[y][x][1]; // G
            row_data[x * 3 + 2] = p.pic[y][x][0]; // R
        }
        file.write(reinterpret_cast<char*>(row_data), row_padded);
    }

    delete[] row_data;
    std::cout << "Saved: " << filename << "\n";
    return true;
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
        if (is_key_pressed('S')) save_bmp(img, "output.bmp");     
        if (is_key_pressed('O')) load_bmp(img, "output.bmp");     
    }

    return 0;
}