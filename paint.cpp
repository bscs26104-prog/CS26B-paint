
 // Roll number: bscs26104

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <cmath>
using namespace std;

Picture img;

const int WIDTH = 400;
const int HEIGHT = 300;
const int HISTORY_SIZE = 10;

int brushSize = 3;
int previousX = 0;
int previousY = 0;
int toolMode = 0;

bool drawingStarted = false;
bool rainbowMode = false;

float lineDistance = 0;

int shapeStartX = 0;
int shapeStartY = 0;

int fillR = 255;
int fillG = 0;
int fillB = 0;

unsigned char undoHistory[HISTORY_SIZE][HEIGHT][WIDTH][3];
unsigned char redoHistory[HISTORY_SIZE][HEIGHT][WIDTH][3];
unsigned char shapeStart[HEIGHT][WIDTH][3];

int undoCount = 0;
int redoCount = 0;

int queueX[WIDTH * HEIGHT];
int queueY[WIDTH * HEIGHT];

void saveCanvas(unsigned char canvas[][WIDTH][3]) {
    int y = 0;

    while (y < HEIGHT) {
        int x = 0;

        while (x < WIDTH) {
            int c = 0;

            while (c < 3) {
                canvas[y][x][c] = img.pic[y][x][c];
                c++;
            }

            x++;
        }

        y++;
    }
}

void loadCanvas(unsigned char canvas[][WIDTH][3]) {
    int y = 0;

    while (y < HEIGHT) {
        int x = 0;

        while (x < WIDTH) {
            int c = 0;

            while (c < 3) {
                img.pic[y][x][c] = canvas[y][x][c];
                c++;
            }

            x++;
        }

        y++;
    }
}

void saveHistory(unsigned char history[][HEIGHT][WIDTH][3], int index) {
    int y = 0;

    while (y < HEIGHT) {
        int x = 0;

        while (x < WIDTH) {
            int c = 0;

            while (c < 3) {
                history[index][y][x][c] = img.pic[y][x][c];
                c++;
            }

            x++;
        }

        y++;
    }
}

void loadHistory(unsigned char history[][HEIGHT][WIDTH][3], int index) {
    int y = 0;

    while (y < HEIGHT) {
        int x = 0;

        while (x < WIDTH) {
            int c = 0;

            while (c < 3) {
                img.pic[y][x][c] = history[index][y][x][c];
                c++;
            }

            x++;
        }

        y++;
    }
}

void pushUndo() {
    if (undoCount == HISTORY_SIZE) {
        int i = 1;

        while (i < HISTORY_SIZE) {
            int y = 0;

            while (y < HEIGHT) {
                int x = 0;

                while (x < WIDTH) {
                    int c = 0;

                    while (c < 3) {
                        undoHistory[i - 1][y][x][c] =
                            undoHistory[i][y][x][c];
                        c++;
                    }

                    x++;
                }

                y++;
            }

            i++;
        }

        undoCount--;
    }

    saveHistory(undoHistory, undoCount);
    undoCount++;
}

void pushRedo() {
    if (redoCount == HISTORY_SIZE) {
        int i = 1;

        while (i < HISTORY_SIZE) {
            int y = 0;

            while (y < HEIGHT) {
                int x = 0;

                while (x < WIDTH) {
                    int c = 0;

                    while (c < 3) {
                        redoHistory[i - 1][y][x][c] =
                            redoHistory[i][y][x][c];
                        c++;
                    }

                    x++;
                }

                y++;
            }

            i++;
        }

        redoCount--;
    }

    saveHistory(redoHistory, redoCount);
    redoCount++;
}

void undo() {
    if (undoCount > 0) {
        pushRedo();
        undoCount--;
        loadHistory(undoHistory, undoCount);
        cout << "Undo successful\n";
    }
    else {
        cout << "Nothing to undo\n";
    }

    drawingStarted = false;
    lineDistance = 0;
}

void redo() {
    if (redoCount > 0) {
        pushUndo();
        redoCount--;
        loadHistory(redoHistory, redoCount);
        cout << "Redo successful\n";
    }
    else {
        cout << "Nothing to redo\n";
    }

    drawingStarted = false;
    lineDistance = 0;
}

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
                }
                else if (colour == 1) {
                    r = 255;
                    g = 165;
                }
                else if (colour == 2) {
                    r = 255;
                    g = 255;
                }
                else if (colour == 3) {
                    g = 200;
                }
                else if (colour == 4) {
                    b = 255;
                }
                else {
                    r = 150;
                    b = 255;
                }
            }

            drawPoint(x, y, r, g, b);
        }

        i++;
    }

    lineDistance += length;
}

void drawSolidLine(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;

    int steps = abs(dx);

    if (abs(dy) > steps) {
        steps = abs(dy);
    }

    int i = 0;

    while (i <= steps) {
        int x = x1;
        int y = y1;

        if (steps > 0) {
            x = x1 + dx * i / steps;
            y = y1 + dy * i / steps;
        }

        drawPoint(x, y, 0, 0, 0);
        i++;
    }
}

void drawRectangle(int x1, int y1, int x2, int y2) {
    drawSolidLine(x1, y1, x2, y1);
    drawSolidLine(x1, y2, x2, y2);
    drawSolidLine(x1, y1, x1, y2);
    drawSolidLine(x2, y1, x2, y2);
}

void drawCircle(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;

    int radius = (int)sqrt((float)(dx * dx + dy * dy));

    int x = -radius;

    while (x <= radius) {
        int y = (int)sqrt((float)(radius * radius - x * x));

        drawPoint(x1 + x, y1 + y, 0, 0, 0);
        drawPoint(x1 + x, y1 - y, 0, 0, 0);

        x++;
    }
}

void fillNeighbour(int x, int y, int targetR, int targetG,
                   int targetB, int &tail) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        if (img.pic[y][x][0] == targetR &&
            img.pic[y][x][1] == targetG &&
            img.pic[y][x][2] == targetB) {

            img.pic[y][x][0] = fillR;
            img.pic[y][x][1] = fillG;
            img.pic[y][x][2] = fillB;

            queueX[tail] = x;
            queueY[tail] = y;
            tail++;
        }
    }
}

void fillBucket(int startX, int startY) {
    if (startX < 0 || startX >= WIDTH ||
        startY < 0 || startY >= HEIGHT) {
        return;
    }

    int targetR = img.pic[startY][startX][0];
    int targetG = img.pic[startY][startX][1];
    int targetB = img.pic[startY][startX][2];

    if (targetR == fillR && targetG == fillG && targetB == fillB) {
        cout << "Area already has this colour\n";
        return;
    }

    int head = 0;
    int tail = 0;

    img.pic[startY][startX][0] = fillR;
    img.pic[startY][startX][1] = fillG;
    img.pic[startY][startX][2] = fillB;

    queueX[tail] = startX;
    queueY[tail] = startY;
    tail++;

    while (head < tail) {
        int x = queueX[head];
        int y = queueY[head];
        head++;

        fillNeighbour(x + 1, y, targetR, targetG, targetB, tail);
        fillNeighbour(x - 1, y, targetR, targetG, targetB, tail);
        fillNeighbour(x, y + 1, targetR, targetG, targetB, tail);
        fillNeighbour(x, y - 1, targetR, targetG, targetB, tail);
    }

    cout << "Bucket fill successful\n";
}

void clearCanvas() {
    int y = 0;

    while (y < HEIGHT) {
        int x = 0;

        while (x < WIDTH) {
            img.pic[y][x][0] = 255;
            img.pic[y][x][1] = 255;
            img.pic[y][x][2] = 255;
            x++;
        }

        y++;
    }
}

int main() {
    img.W = WIDTH;
    img.H = HEIGHT;

    clearCanvas();

    cout << "============================\n";
    cout << "      PAINT APPLICATION\n";
    cout << "============================\n";
    cout << "B: Brush Mode\n";
    cout << "L: Straight Line Tool\n";
    cout << "R: Rectangle Tool\n";
    cout << "C: Circle Tool\n";
    cout << "F: Fill Bucket Tool\n";
    cout << "1: Red  2: Blue  3: Green\n";
    cout << "4: Yellow  5: Purple  6: Orange\n";
    cout << "T: Rainbow Brush ON/OFF\n";
    cout << "U: Undo\n";
    cout << "Y: Redo\n";
    cout << "+ or =: Increase Brush Size\n";
    cout << "-: Decrease Brush Size\n";
    cout << "Right Mouse: Eraser in Brush Mode\n";
    cout << "Q: Quit\n";
    cout << "============================\n";

    while (display(img, 60)) {

        if (is_key_pressed('Q')) {
            close_display();
        }

        if (is_key_pressed('U')) {
            undo();
        }

        if (is_key_pressed('Y')) {
            redo();
        }

        if (is_key_pressed('B')) {
            toolMode = 0;
            drawingStarted = false;
            cout << "Brush Mode\n";
        }

        if (is_key_pressed('L')) {
            toolMode = 1;
            drawingStarted = false;
            cout << "Straight Line Tool\n";
        }

        if (is_key_pressed('R')) {
            toolMode = 2;
            drawingStarted = false;
            cout << "Rectangle Tool\n";
        }

        if (is_key_pressed('C')) {
            toolMode = 3;
            drawingStarted = false;
            cout << "Circle Tool\n";
        }

        if (is_key_pressed('F')) {
            toolMode = 4;
            drawingStarted = false;
            cout << "Fill Bucket Tool\n";
        }

        if (is_key_pressed('1')) {
            fillR = 255;
            fillG = 0;
            fillB = 0;
            cout << "Fill colour: Red\n";
        }

        if (is_key_pressed('2')) {
            fillR = 0;
            fillG = 0;
            fillB = 255;
            cout << "Fill colour: Blue\n";
        }

        if (is_key_pressed('3')) {
            fillR = 0;
            fillG = 200;
            fillB = 0;
            cout << "Fill colour: Green\n";
        }

        if (is_key_pressed('4')) {
            fillR = 255;
            fillG = 255;
            fillB = 0;
            cout << "Fill colour: Yellow\n";
        }

        if (is_key_pressed('5')) {
            fillR = 150;
            fillG = 0;
            fillB = 255;
            cout << "Fill colour: Purple\n";
        }

        if (is_key_pressed('6')) {
            fillR = 255;
            fillG = 165;
            fillB = 0;
            cout << "Fill colour: Orange\n";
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

        if (toolMode == 0) {
            if (leftDown || rightDown) {
                Position pos = get_mouse_pos();

                if (!drawingStarted) {
                    pushUndo();
                    redoCount = 0;
                    lineDistance = 0;

                    drawDashedLine(
                        pos.x, pos.y,
                        pos.x, pos.y, rightDown
                    );
                }
                else {
                    drawDashedLine(
                        previousX, previousY,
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
        else if (toolMode == 4) {
            if (leftDown && !drawingStarted) {
                Position pos = get_mouse_pos();

                pushUndo();
                redoCount = 0;

                fillBucket(pos.x, pos.y);
                drawingStarted = true;
            }

            if (!leftDown) {
                drawingStarted = false;
            }
        }
        else {
            if (leftDown) {
                Position pos = get_mouse_pos();

                if (!drawingStarted) {
                    pushUndo();
                    redoCount = 0;

                    saveCanvas(shapeStart);

                    shapeStartX = pos.x;
                    shapeStartY = pos.y;

                    drawingStarted = true;
                }

                loadCanvas(shapeStart);

                if (toolMode == 1) {
                    drawSolidLine(
                        shapeStartX, shapeStartY,
                        pos.x, pos.y
                    );
                }
                else if (toolMode == 2) {
                    drawRectangle(
                        shapeStartX, shapeStartY,
                        pos.x, pos.y
                    );
                }
                else if (toolMode == 3) {
                    drawCircle(
                        shapeStartX, shapeStartY,
                        pos.x, pos.y
                    );
                }
            }
            else {
                drawingStarted = false;
            }
        }
    }

    return 0;
}
