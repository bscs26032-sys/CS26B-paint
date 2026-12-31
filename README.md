# C++ Paint Application

**Roll Number:** bscs26032  
**Course:** Programming Fundamentals  

A simple paint and image-processing application built in C++ with Raylib using only `while` loops and a custom 24-bit BMP loader/saver.

## Features
- **Drawing & Eraser:** Freehand brush (left click) and eraser (right click)
- **Color Palette:** 10 colors selectable via keys `0`–`9`
- **File I/O:** Save (`S`) and Load (`O`) 24-bit BMP images (`output.bmp`)
- **Color Filters:** Greyscale (`G`), Red channel (`R`), Tint (`T`)
- **Image Transforms:** Mirror (`M`), Crop, Border (`B`), Frame (`F`), Stretch, Scale
- **Shapes & Text:** Line (`L`), Rectangle (`Q`), Circle (`K`), Triangle (`Y`), Arc (`A`), Polygon (`P`), Text, Number Input

## Controls
| Key / Action | Function |
|---|---|
| Left Click (hold) | Draw with brush |
| Right Click (hold) | Erase |
| `1` – `0` | Select color (Black, Red, Green, Blue, Yellow, Orange, Purple, Cyan, Pink, Grey) |
| `C` | Clear canvas |
| `S` / `O` | Save / Load `output.bmp` |
| `G` / `R` / `T` | Greyscale / Red filter / Tint |
| `M` | Mirror (horizontal flip) |
| `B` / `F` | Border / Double Frame |
| `L` / `Q` / `K` | Line / Rectangle / Circle |
| `Y` / `A` / `P` | Triangle / Arc / Polygon (Hexagon) |
| `+` / `-` | Increase / Decrease brush size |

## Build & Run
```powershell
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/include -LC:/raylib/lib -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe