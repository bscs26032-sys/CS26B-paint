// Roll number: bscs26032
#include "picture.h"
#include "helper.h"
#include <algorithm>
#include <fstream>
#include <iostream>

Picture img;
unsigned char temp_pic[1000][1000][3];

void init_canvas(Picture& p, int w, int h, RGB bg) {
    p.W = std::min(w, 1000);
    p.H = std::min(h, 1000);
    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            p.pic[y][x][0] = bg.r;
            p.pic[y][x][1] = bg.g;
            p.pic[y][x][2] = bg.b;
            x++;
        }
        y++;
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
    int dy = -radius;
    while (dy <= radius) {
        int dx = -radius;
        while (dx <= radius) {
            if (dx * dx + dy * dy <= radius * radius) {
                set_pixel(p, cx + dx, cy + dy, c);
            }
            dx++;
        }
        dy++;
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
    int i = 0;
    while (i < height) {
        file.read(reinterpret_cast<char*>(row_data), row_padded);
        int y = bottom_up ? (height - 1 - i) : i;
        if (y >= 0 && y < p.H) {
            int x = 0;
            while (x < p.W) {
                p.pic[y][x][2] = row_data[x * 3 + 0];
                p.pic[y][x][1] = row_data[x * 3 + 1];
                p.pic[y][x][0] = row_data[x * 3 + 2];
                x++;
            }
        }
        i++;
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
    int y = p.H - 1;
    while (y >= 0) {
        int x = 0;
        while (x < p.W) {
            row_data[x * 3 + 0] = p.pic[y][x][2];
            row_data[x * 3 + 1] = p.pic[y][x][1];
            row_data[x * 3 + 2] = p.pic[y][x][0];
            x++;
        }
        file.write(reinterpret_cast<char*>(row_data), row_padded);
        y--;
    }

    delete[] row_data;
    std::cout << "Saved: " << filename << "\n";
    return true;
}

unsigned char clamp_byte(int val) {
    if (val < 0) return 0;
    if (val > 255) return 255;
    return static_cast<unsigned char>(val);
}

void grey(Picture& p) {
    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            int avg = (p.pic[y][x][0] + p.pic[y][x][1] + p.pic[y][x][2]) / 3;
            p.pic[y][x][0] = avg;
            p.pic[y][x][1] = avg;
            p.pic[y][x][2] = avg;
            x++;
        }
        y++;
    }
}

void red(Picture& p) {
    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            p.pic[y][x][1] = 0;
            p.pic[y][x][2] = 0;
            x++;
        }
        y++;
    }
}

void tint(Picture& p, int dr, int dg, int db) {
    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            p.pic[y][x][0] = clamp_byte(p.pic[y][x][0] + dr);
            p.pic[y][x][1] = clamp_byte(p.pic[y][x][1] + dg);
            p.pic[y][x][2] = clamp_byte(p.pic[y][x][2] + db);
            x++;
        }
        y++;
    }
}

void mirror(Picture& p, bool horizontal) {
    if (horizontal) {
        int y = 0;
        while (y < p.H) {
            int x = 0;
            while (x < p.W / 2) {
                int ox = p.W - 1 - x;
                int c = 0;
                while (c < 3) {
                    std::swap(p.pic[y][x][c], p.pic[y][ox][c]);
                    c++;
                }
                x++;
            }
            y++;
        }
    } else {
        int y = 0;
        while (y < p.H / 2) {
            int oy = p.H - 1 - y;
            int x = 0;
            while (x < p.W) {
                int c = 0;
                while (c < 3) {
                    std::swap(p.pic[y][x][c], p.pic[oy][x][c]);
                    c++;
                }
                x++;
            }
            y++;
        }
    }
}

void crop(Picture& p, int x1, int y1, int x2, int y2) {
    x1 = std::max(0, std::min(x1, p.W - 1));
    x2 = std::max(0, std::min(x2, p.W - 1));
    y1 = std::max(0, std::min(y1, p.H - 1));
    y2 = std::max(0, std::min(y2, p.H - 1));
    if (x1 > x2) std::swap(x1, x2);
    if (y1 > y2) std::swap(y1, y2);

    int newW = x2 - x1 + 1;
    int newH = y2 - y1 + 1;
    int y = 0;
    while (y < newH) {
        int x = 0;
        while (x < newW) {
            int c = 0;
            while (c < 3) {
                temp_pic[y][x][c] = p.pic[y1 + y][x1 + x][c];
                c++;
            }
            x++;
        }
        y++;
    }
    p.W = newW;
    p.H = newH;
    y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            int c = 0;
            while (c < 3) {
                p.pic[y][x][c] = temp_pic[y][x][c];
                c++;
            }
            x++;
        }
        y++;
    }
}

void border(Picture& p, int thickness, RGB c) {
    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            if (x < thickness || x >= p.W - thickness || y < thickness || y >= p.H - thickness) {
                set_pixel(p, x, y, c);
            }
            x++;
        }
        y++;
    }
}

void frame(Picture& p, int thickness, RGB outer, RGB inner) {
    border(p, thickness, outer);
    int inner_t = thickness / 2;
    int y = thickness;
    while (y < p.H - thickness) {
        int x = thickness;
        while (x < p.W - thickness) {
            if (x < thickness + inner_t || x >= p.W - thickness - inner_t ||
                y < thickness + inner_t || y >= p.H - thickness - inner_t) {
                set_pixel(p, x, y, inner);
            }
            x++;
        }
        y++;
    }
}

void stretch(Picture& p, int newW, int newH) {
    newW = std::max(1, std::min(newW, 1000));
    newH = std::max(1, std::min(newH, 1000));
    int y = 0;
    while (y < newH) {
        int sy = (y * p.H) / newH;
        int x = 0;
        while (x < newW) {
            int sx = (x * p.W) / newW;
            int c = 0;
            while (c < 3) {
                temp_pic[y][x][c] = p.pic[sy][sx][c];
                c++;
            }
            x++;
        }
        y++;
    }
    p.W = newW;
    p.H = newH;
    y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            int c = 0;
            while (c < 3) {
                p.pic[y][x][c] = temp_pic[y][x][c];
                c++;
            }
            x++;
        }
        y++;
    }
}

void scale(Picture& p, float factor) {
    int newW = static_cast<int>(p.W * factor);
    int newH = static_cast<int>(p.H * factor);
    stretch(p, newW, newH);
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
        if (is_key_pressed('G')) grey(img);
        if (is_key_pressed('R')) red(img);
        if (is_key_pressed('T')) tint(img, 20, -10, 30);
        if (is_key_pressed('M')) mirror(img, true);
        if (is_key_pressed('B')) border(img, 10, {0, 0, 0});
        if (is_key_pressed('F')) frame(img, 15, {120, 60, 20}, {255, 215, 0});
    }

    return 0;
}