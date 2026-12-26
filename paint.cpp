
// Roll number: bscs26104

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <cmath>
using namespace std;

Picture img;

int brushSize = 3;
int previousX = 0;
int previousY = 0;

bool drawingStarted = false;
bool rainbowMode = false;

float lineDistance = 0;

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

void drawDashedLine(int x1, int y1, int x2, int y2, bool erase) {
    int dx = x2 - x1;
    int dy = y2 - y1;

    int steps = abs(dx);

    if (abs(dy) > steps) {
        steps = abs(dy);
    }

    float length = sqrt((float)(dx * dx + dy * dy));

    int i = 0;

    while (i <= steps) {
        float distanceAlong = 0;

        if (steps > 0) {
            distanceAlong = length * i / steps;
        }

        float currentDistance = lineDistance + distanceAlong;
        float patternPosition = fmod(currentDistance, 20.0f);

        if (patternPosition < 12.0f) {
            int x = x1;
            int y = y1;

            if (steps > 0) {
                x = x1 + dx * i / steps;
                y = y1 + dy * i / steps;
            }

            int r = 0;
            int g = 0;
            int b = 0;

            if (erase) {
                r = 255;
                g = 255;
                b = 255;
            }
            else if (rainbowMode) {
                int colour = ((int)(currentDistance / 12)) % 6;

                if (colour == 0) {
                    r = 255;
                    g = 0;
                    b = 0;
                }
                else if (colour == 1) {
                    r = 255;
                    g = 165;
                    b = 0;
                }
                else if (colour == 2) {
                    r = 255;
                    g = 255;
                    b = 0;
                }
                else if (colour == 3) {
                    r = 0;
                    g = 200;
                    b = 0;
                }
                else if (colour == 4) {
                    r = 0;
                    g = 0;
                    b = 255;
                }
                else {
                    r = 150;
                    g = 0;
                    b = 255;
                }
            }

            drawPoint(x, y, r, g, b);
        }

        i++;
    }

    lineDistance += length;
}

void clearCanvas() {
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
}

int main() {
    img.W = 400;
    img.H = 300;

    clearCanvas();

    cout << "============================\n";
    cout << "      PAINT APPLICATION\n";
    cout << "============================\n";
    cout << "Left Mouse: Dashed Drawing\n";
    cout << "Right Mouse: Dashed Eraser\n";
    cout << "T: Rainbow Brush ON/OFF\n";
    cout << "+ or =: Increase Brush Size\n";
    cout << "-: Decrease Brush Size\n";
    cout << "Q: Quit\n";
    cout << "============================\n";

    while (display(img, 60)) {

        if (is_key_pressed('Q')) {
            close_display();
        }

        if (is_key_pressed('T')) {
            rainbowMode = !rainbowMode;

            if (rainbowMode) {
                cout << "Rainbow Brush: ON\n";
            }
            else {
                cout << "Rainbow Brush: OFF\n";
            }
        }

        if (is_key_pressed('=') || is_key_pressed('+')) {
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

            if (drawingStarted) {
                drawDashedLine(
                    previousX, previousY,
                    pos.x, pos.y, rightDown
                );
            }
            else {
                lineDistance = 0;

                drawDashedLine(
                    pos.x, pos.y,
                    pos.x, pos.y, rightDown
                );
            }

            previousX = pos.x;
            previousY = pos.y;

            drawingStarted = true;
        }
        else {
            drawingStarted = false;
            lineDistance = 0;
        }
    }

    return 0;
}
