
// Roll number: bscs26104

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
using namespace std;

Picture img;
int brushSize = 3;
int previousX = 0;
int previousY = 0;
bool drawingStarted = false;

void drawPoint(int x, int y, int r, int g, int b) {
    int dy = -brushSize;

    while (dy <= brushSize) {
        int dx = -brushSize;

        while (dx <= brushSize) {
            int px = x + dx;
            int py = y + dy;

            if (px >= 0 && px < img.W &&
                py >= 0 && py < img.H) {
                img.pic[py][px][0] = r;
                img.pic[py][px][1] = g;
                img.pic[py][px][2] = b;
            }

            dx++;
        }
        dy++;
    }
}

void drawDottedLine(int x1, int y1, int x2, int y2, int r, int g, int b) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int steps = dx;

    if (dy > steps) {
        steps = dy;
    }

    int i = 0;

    while (i <= steps) {
        if ((i / 6) % 2 == 0) {
            int x = x1 + (x2 - x1) * i / (steps == 0 ? 1 : steps);
            int y = y1 + (y2 - y1) * i / (steps == 0 ? 1 : steps);

            drawPoint(x, y, r, g, b);
        }

        i++;
    }
}

int main() {
    img.W = 400;
    img.H = 300;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = 255;
            img.pic[y][x][1] = 255;
            img.pic[y][x][2] = 255;
            x++;
        }
        y++;
    }

    cout << "PAINT APPLICATION\n";
    cout << "Left mouse: Dotted drawing\n";
    cout << "Right mouse: Dotted eraser\n";
    cout << "+ : Increase brush size\n";
    cout << "- : Decrease brush size\n";
    cout << "Q : Quit\n";

    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();
        }

        if (is_key_pressed('=')) {
            if (brushSize < 15) {
                brushSize++;
            }
        }

        if (is_key_pressed('-')) {
            if (brushSize > 1) {
                brushSize--;
            }
        }

        bool leftDown = is_mouse_left_down();
        bool rightDown = is_mouse_right_down();

        if (leftDown || rightDown) {
            Position pos = get_mouse_pos();

            int r = 0;
            int g = 0;
            int b = 0;

            if (rightDown) {
                r = 255;
                g = 255;
                b = 255;
            }

            if (drawingStarted) {
                drawDottedLine(previousX, previousY, pos.x, pos.y, r, g, b);
            }
            else {
                drawPoint(pos.x, pos.y, r, g, b);
            }

            previousX = pos.x;
            previousY = pos.y;
            drawingStarted = true;
        }
        else {
            drawingStarted = false;
        }
    }

    return 0;
}
