// Roll number: bscs26032
#include "picture.h"
#include "helper.h"
#include <fstream>
#include <iostream>
#include <cmath>

using namespace std;

Picture img;
unsigned char temp_pic[1000][1000][3];

int min_val(int a, int b) {
    if (a < b) return a;
    return b;
}

int max_val(int a, int b) {
    if (a > b) return a;
    return b;
}

void swap_int(int& a, int& b) {
    int t = a;
    a = b;
    b = t;
}

void swap_byte(unsigned char& a, unsigned char& b) {
    unsigned char t = a;
    a = b;
    b = t;
}

void init_canvas(Picture& p, int w, int h, RGB bg) {
    p.W = min_val(w, 1000);
    p.H = min_val(h, 1000);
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

bool load_bmp(Picture& p, const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file) {
        cout << "File nahi mili: " << filename << "\n";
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

    p.W = min_val(width, 1000);
    p.H = min_val(height, 1000);

    int row_padded = (width * 3 + 3) & (~3);
    unsigned char* row_data = new unsigned char[row_padded];

    file.seekg(offset, ios::beg);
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
    cout << "Loaded: " << filename << "\n";
    return true;
}

bool save_bmp(const Picture& p, const string& filename) {
    ofstream file(filename, ios::binary);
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
    cout << "Saved: " << filename << "\n";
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
                    swap_byte(p.pic[y][x][c], p.pic[y][ox][c]);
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
                    swap_byte(p.pic[y][x][c], p.pic[oy][x][c]);
                    c++;
                }
                x++;
            }
            y++;
        }
    }
}

void crop(Picture& p, int x1, int y1, int x2, int y2) {
    x1 = max_val(0, min_val(x1, p.W - 1));
    x2 = max_val(0, min_val(x2, p.W - 1));
    y1 = max_val(0, min_val(y1, p.H - 1));
    y2 = max_val(0, min_val(y2, p.H - 1));
    if (x1 > x2) swap_int(x1, x2);
    if (y1 > y2) swap_int(y1, y2);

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
    newW = max_val(1, min_val(newW, 1000));
    newH = max_val(1, min_val(newH, 1000));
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

void line(Picture& p, int x1, int y1, int x2, int y2, RGB c) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (true) {
        set_pixel(p, x1, y1, c);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

void rectangle(Picture& p, int x1, int y1, int x2, int y2, RGB c, bool filled) {
    if (x1 > x2) swap_int(x1, x2);
    if (y1 > y2) swap_int(y1, y2);

    if (filled) {
        int y = y1;
        while (y <= y2) {
            int x = x1;
            while (x <= x2) {
                set_pixel(p, x, y, c);
                x++;
            }
            y++;
        }
    } else {
        line(p, x1, y1, x2, y1, c);
        line(p, x2, y1, x2, y2, c);
        line(p, x2, y2, x1, y2, c);
        line(p, x1, y2, x1, y1, c);
    }
}

void circle(Picture& p, int cx, int cy, int r, RGB c, bool filled) {
    if (filled) {
        int dy = -r;
        while (dy <= r) {
            int dx = -r;
            while (dx <= r) {
                if (dx * dx + dy * dy <= r * r) {
                    set_pixel(p, cx + dx, cy + dy, c);
                }
                dx++;
            }
            dy++;
        }
    } else {
        int deg = 0;
        while (deg < 360) {
            float rad = deg * 3.14159265f / 180.0f;
            int x = cx + static_cast<int>(r * cos(rad));
            int y = cy + static_cast<int>(r * sin(rad));
            set_pixel(p, x, y, c);
            deg++;
        }
    }
}

void triangle(Picture& p, int x1, int y1, int x2, int y2, int x3, int y3, RGB c) {
    line(p, x1, y1, x2, y2, c);
    line(p, x2, y2, x3, y3, c);
    line(p, x3, y3, x1, y1, c);
}

void arc(Picture& p, int cx, int cy, int r, float start_deg, float end_deg, RGB c) {
    float deg = start_deg;
    while (deg <= end_deg) {
        float rad = deg * 3.14159265f / 180.0f;
        int x = cx + static_cast<int>(r * cos(rad));
        int y = cy + static_cast<int>(r * sin(rad));
        set_pixel(p, x, y, c);
        deg += 0.5f;
    }
}

void shape(Picture& p, int cx, int cy, int r, int sides, RGB c) {
    if (sides < 3) return;
    int i = 0;
    while (i < sides) {
        float a1 = (2.0f * 3.14159265f * i) / sides;
        float a2 = (2.0f * 3.14159265f * (i + 1)) / sides;
        int x1 = cx + static_cast<int>(r * cos(a1));
        int y1 = cy + static_cast<int>(r * sin(a1));
        int x2 = cx + static_cast<int>(r * cos(a2));
        int y2 = cy + static_cast<int>(r * sin(a2));
        line(p, x1, y1, x2, y2, c);
        i++;
    }
}

void text(Picture& p, int x, int y, const string& str, RGB c) {
    int i = 0;
    while (i < static_cast<int>(str.length())) {
        char ch = str[i];
        int bx = x + i * 8;
        if (ch != ' ') {
            rectangle(p, bx, y, bx + 5, y + 7, c, false);
        }
        i++;
    }
}

int read_number(const string& prompt) {
    int num;
    cout << prompt;
    cin >> num;
    return num;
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
        if (is_key_pressed('5')) current_color = {255, 255, 0};
        if (is_key_pressed('6')) current_color = {255, 165, 0};
        if (is_key_pressed('7')) current_color = {128, 0, 128};
        if (is_key_pressed('8')) current_color = {0, 255, 255};
        if (is_key_pressed('9')) current_color = {255, 192, 203};
        if (is_key_pressed('0')) current_color = {128, 128, 128};
        if (is_key_pressed('S')) save_bmp(img, "output.bmp");
        if (is_key_pressed('O')) load_bmp(img, "output.bmp");
        if (is_key_pressed('G')) grey(img);
        if (is_key_pressed('R')) red(img);
        if (is_key_pressed('T')) tint(img, 20, -10, 30);
        if (is_key_pressed('M')) mirror(img, true);
        if (is_key_pressed('B')) border(img, 10, {0, 0, 0});
        if (is_key_pressed('F')) frame(img, 15, {120, 60, 20}, {255, 215, 0});

        if (is_key_pressed('L')) line(img, 100, 100, 400, 300, current_color);
        if (is_key_pressed('Q')) rectangle(img, 150, 150, 350, 280, current_color, false);
        if (is_key_pressed('K')) circle(img, 400, 300, 80, current_color, false);
        if (is_key_pressed('Y')) triangle(img, 400, 100, 300, 250, 500, 250, current_color);
        if (is_key_pressed('A')) arc(img, 400, 300, 100, 0, 180, current_color);
        if (is_key_pressed('P')) shape(img, 400, 300, 90, 6, current_color);

        if (is_key_pressed('=') || is_key_pressed('+')) brush_size = min_val(brush_size + 2, 30);
        if (is_key_pressed('-')) brush_size = max_val(brush_size - 2, 1);
    }

    return 0;
}