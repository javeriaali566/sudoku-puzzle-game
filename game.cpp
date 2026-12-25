#include "util.h"
#include <iostream>
#include <string>
#include <cmath>

using namespace std;

const int WIN_W = 1366;
const int WIN_H = 768;
const int ROW = 9;
const int COL = 9;


int grid[ROW][COL] = {
    {5,3,0, 0,7,0, 0,0,0},
    {6,0,0, 1,9,5, 0,0,0},
    {0,9,8, 0,0,0, 0,6,0},
    {8,0,0, 0,6,0, 0,0,3},
    {4,0,0, 8,0,3, 0,0,1},
    {7,0,0, 0,2,0, 0,0,6},
    {0,6,0, 0,0,0, 2,8,0},
    {0,0,0, 4,1,9, 0,0,5},
    {0,0,0, 0,8,0, 0,7,9}
};

int fixedGrid[ROW][COL] = {0};

int selectedRow = -1;
int selectedCol = -1;
int score = 0;
int mistakes = 0;
string statusMsg = "Click a cell, then press 1-9 (0 to clear)";

// Cached grid rect for hit-testing
int boardX = 0, boardY = 0, boardCell = 0;

// Right-panel Reset button rect
int rstX = 0, rstY = 0, rstW = 0, rstH = 0;

void initFixedCells() {
    for (int r = 0; r < ROW; r++) {
        for (int c = 0; c < COL; c++) {
            fixedGrid[r][c] = (grid[r][c] != 0) ? 1 : 0;
        }
    }
}

void resetPuzzle() {
    int initial[ROW][COL] = {
        {5,3,0, 0,7,0, 0,0,0},
        {6,0,0, 1,9,5, 0,0,0},
        {0,9,8, 0,0,0, 0,6,0},
        {8,0,0, 0,6,0, 0,0,3},
        {4,0,0, 8,0,3, 0,0,1},
        {7,0,0, 0,2,0, 0,0,6},
        {0,6,0, 0,0,0, 2,8,0},
        {0,0,0, 4,1,9, 0,0,5},
        {0,0,0, 0,8,0, 0,7,9}
    };
    for (int r = 0; r < ROW; r++) {
        for (int c = 0; c < COL; c++) {
            grid[r][c] = initial[r][c];
        }
    }
    score = 0;
    mistakes = 0;
    selectedRow = -1;
    selectedCol = -1;
    statusMsg = "Puzzle reset.";
}

bool isValidMove(int row, int col, int num) {
    if (num < 1 || num > 9) return false;

    for (int c = 0; c < COL; c++) {
        if (c != col && grid[row][c] == num) return false;
    }



    for (int r = 0; r < ROW; r++) {
        if (r != row && grid[r][col] == num) return false;
    }

    int boxRow = (row / 3) * 3;
    int boxCol = (col / 3) * 3;
    for (int r = boxRow; r < boxRow + 3; r++) {
        for (int c = boxCol; c < boxCol + 3; c++) {
            if ((r != row || c != col) && grid[r][c] == num) return false;
        }
    }
    return true;
}



bool isBoardSolved() {
    for (int r = 0; r < ROW; r++) {
        for (int c = 0; c < COL; c++) {
            if (grid[r][c] == 0) return false;
            if (!isValidMove(r, c, grid[r][c])) return false;
        }
    }
    return true;
}




void drawPanelBox(int x, int y, int w, int h, int fillIdx, int borderIdx) {
    DrawRoundRect(x, y, w, h, colors[borderIdx], 6);
    DrawRoundRect(x + 2, y + 2, w - 4, h - 4, colors[fillIdx], 4);
}



void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


void drawHeadingBoard(int x, int y, int w, int h) {
    drawPanelBox(x, y, w, h, DARK_SLATE_GRAY, STEEL_BLUE);
    DrawString(x + 24, y + h - 36, "WELCOME TO SUDOKU", colors[WHITE]);
    DrawString(x + 24, y + 18, "9x9 Grid  |  Row, Column & 3x3 Box Rules  |  Reserved Clues Locked", colors[LIGHT_SKY_BLUE]);
}



void leftGridpanel(int x, int y, int w, int h) {
    drawPanelBox(x, y, w, h, DARK_SLATE_GRAY, STEEL_BLUE);

    int pad = 24;
    int availW = w - 2 * pad;
    int availH = h - 2 * pad;
    int cell = (availW < availH) ? (availW / COL) : (availH / ROW);

    int gridW = cell * COL;
    int gridH = cell * ROW;
    int gx = x + (w - gridW) / 2;
    int gy = y + (h - gridH) / 2;

    boardX = gx;
    boardY = gy;
    boardCell = cell;

    for (int r = 0; r < ROW; r++) {
        for (int c = 0; c < COL; c++) {
            int cx = gx + c * cell;
            int cy = gy + (ROW - 1 - r) * cell;

            int bg = BLACK;
            if (r == selectedRow && c == selectedCol) {
                bg = NAVY;
            } else if (selectedRow != -1 && (r == selectedRow || c == selectedCol)) {
                bg = DARK_GRAY;
            }
            DrawSquare(cx, cy, cell, colors[bg]);

            int val = grid[r][c];
            if (val != 0) {
                bool valid = isValidMove(r, c, val);
                int txtCol = WHITE;
                if (!valid) txtCol = RED;
                else if (fixedGrid[r][c] == 1) txtCol = CYAN;
                else txtCol = GOLD;

                string s = Num2Str(val);
                DrawString(cx + cell / 2 - 5, cy + cell / 2 - 6, s, colors[txtCol]);
            }
        }
    }

    // Thin cell lines + thick 3x3 box borders
    for (int i = 0; i <= ROW; i++) {
        int thick = (i % 3 == 0) ? 4 : 1;
        int colIdx = (i % 3 == 0) ? WHITE : DIM_GRAY;
        int ly = gy + i * cell;
        DrawLine(gx, ly, gx + gridW, ly, thick, colors[colIdx]);
    }
    for (int j = 0; j <= COL; j++) {
        int thick = (j % 3 == 0) ? 4 : 1;
        int colIdx = (j % 3 == 0) ? WHITE : DIM_GRAY;
        int lx = gx + j * cell;
        DrawLine(lx, gy, lx, gy + gridH, thick, colors[colIdx]);
    }
}




void rightMenuboard(int x, int y, int w, int h) {
    drawPanelBox(x, y, w, h, DARK_SLATE_GRAY, STEEL_BLUE);

    DrawString(x + 22, y + h - 40, "GAME INFO", colors[WHITE]);
    DrawString(x + 22, y + h - 90, "Score:    " + Num2Str(score), colors[GOLD]);
    DrawString(x + 22, y + h - 125, "Mistakes: " + Num2Str(mistakes), colors[RED]);

    string selText = (selectedRow >= 0)
        ? ("Cell: R" + Num2Str(selectedRow + 1) + " C" + Num2Str(selectedCol + 1))
        : "Cell: None";
    DrawString(x + 22, y + h - 165, selText, colors[LIGHT_GRAY]);

    DrawString(x + 22, y + h - 220, "Status:", colors[WHITE]);
    DrawString(x + 22, y + h - 248, statusMsg, colors[LIGHT_SKY_BLUE]);

    // Reset button
    rstX = x + 22;
    rstY = y + 28;
    rstW = w - 44;
    rstH = 50;
    DrawRoundRect(rstX, rstY, rstW, rstH, colors[STEEL_BLUE], 6);
    DrawString(rstX + rstW / 2 - 34, rstY + 18, "RESET", colors[WHITE]);
}

void GameDisplay() {
    glClearColor(0.05, 0.06, 0.09, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    int margin = 16;
    int gap = 14;

    int headH = 88;
    int headY = WIN_H - margin - headH;
    drawHeadingBoard(margin, headY, WIN_W - 2 * margin, headH);

    int bodyY = margin;
    int bodyH = headY - gap - bodyY;
    int leftW = (WIN_W - 2 * margin - gap) * 65 / 100;
    int rightW = (WIN_W - 2 * margin - gap) - leftW;

    leftGridpanel(margin, bodyY, leftW, bodyH);
    rightMenuboard(margin + leftW + gap, bodyY, rightW, bodyH);

    glutSwapBuffers();
}

void NonPrintableKeys(int key, int x, int y) {
    if (selectedRow == -1 || selectedCol == -1) {
        selectedRow = 0;
        selectedCol = 0;
    } else {
        if (key == GLUT_KEY_LEFT  && selectedCol > 0)       selectedCol--;
        if (key == GLUT_KEY_RIGHT && selectedCol < COL - 1) selectedCol++;
        if (key == GLUT_KEY_UP    && selectedRow > 0)       selectedRow--;
        if (key == GLUT_KEY_DOWN  && selectedRow < ROW - 1) selectedRow++;
    }
    glutPostRedisplay();
}



void PrintableKeys(unsigned char key, int x, int y) {
    if (key == 27) exit(0);

    if (selectedRow < 0 || selectedCol < 0) return;

    if (key == '0' || key == 8 || key == 127) {
        if (fixedGrid[selectedRow][selectedCol] == 1) {
            statusMsg = "Reserved clue cannot be cleared!";
        } else {
            grid[selectedRow][selectedCol] = 0;
            statusMsg = "Cell cleared.";
        }
        glutPostRedisplay();
        return;
    }

    if (key >= '1' && key <= '9') {
        if (fixedGrid[selectedRow][selectedCol] == 1) {
            statusMsg = "Reserved clue is locked!";
            glutPostRedisplay();
            return;
        }

        int num = key - '0';
        if (isValidMove(selectedRow, selectedCol, num)) {
            grid[selectedRow][selectedCol] = num;
            score += 10;
            statusMsg = isBoardSolved() ? "YOU WIN!" : "Valid move (+10)";
        } else {
            grid[selectedRow][selectedCol] = num;
            mistakes++;
            score -= 5;
            statusMsg = "Conflict in row/col/3x3 box!";
        }
        glutPostRedisplay();
    }
}

void Timer(int unused) {
    glutTimerFunc(100, Timer, 0);
}

void MouseMoved(int x, int y) {}
void MousePressedAndMoved(int x, int y) {}


void MouseClicked(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int glY = WIN_H - y;

        // Check Reset button
        if (x >= rstX && x <= rstX + rstW && glY >= rstY && glY <= rstY + rstH) {
            resetPuzzle();
            glutPostRedisplay();
            return;
        }

        int totalW = boardCell * COL;
        int totalH = boardCell * ROW;
        if (x >= boardX && x < boardX + totalW && glY >= boardY && glY < boardY + totalH) {
            selectedCol = (x - boardX) / boardCell;
            selectedRow = (ROW - 1) - ((glY - boardY) / boardCell);
            statusMsg = "Selected cell ready for 1-9.";
            glutPostRedisplay();
        }
    }
}

int main(int argc, char* argv[]) {
    InitRandomizer();
    initFixedCells();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(50, 50);
    glutInitWindowSize(WIN_W, WIN_H);
    glutCreateWindow("Sudoku - PF OpenGL");
    SetCanvasSize(WIN_W, WIN_H);

    glutDisplayFunc(GameDisplay);
    glutSpecialFunc(NonPrintableKeys);
    glutKeyboardFunc(PrintableKeys);
    glutMouseFunc(MouseClicked);
    glutPassiveMotionFunc(MouseMoved);
    glutMotionFunc(MousePressedAndMoved);
    glutTimerFunc(100, Timer, 0);

    glutMainLoop();
    return 0;
}