#include <iostream>
#include <conio.h>
#include <windows.h>
using namespace std;

// Game state variables
bool gameOver;
const int width = 20;
const int height = 20;
int x, y, fruitX, fruitY, score;
int tailX[100], tailY[100];
int nTail;

// Console handle for flicker-free drawing
HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

// Directions
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirection dir;

// Setup the game
void Setup() {
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
    nTail = 0;
}

// Draw the game state (flicker-free)
void Draw() {
    COORD cursorPos = {0, 0};
    SetConsoleCursorPosition(hConsole, cursorPos);

    // Top wall
    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;

    // Game grid
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (j == 0) cout << "#";  // Left wall

            if (i == y && j == x) cout << "O"; // Snake head
            else if (i == fruitY && j == fruitX) cout << "*"; // Fruit
            else {
                bool printed = false;
                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        cout << "o";
                        printed = true;
                        break;
                    }
                }
                if (!printed) cout << " ";
            }

            if (j == width - 1) cout << "#"; // Right wall
        }
        cout << endl;
    }

    // Bottom wall
    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;

    // Instructions
    cout << "Controls:\n";
    cout << "  W - Up\n";
    cout << "  S - Down\n";
    cout << "  A - Left\n";
    cout << "  D - Right\n";
    cout << "  X - Exit\n";

    // Score
    cout << "Score: " << score << endl;
}

// Handle user input
void Input() {
    if (_kbhit()) {
        switch (_getch()) {
            case 'a': dir = LEFT; break;
            case 'd': dir = RIGHT; break;
            case 'w': dir = UP; break;
            case 's': dir = DOWN; break;
            case 'x': gameOver = true; break;
        }
    }
}

// Update the game logic
void Logic() {
    // Tail following
    int prevX = tailX[0], prevY = tailY[0];
    tailX[0] = x;
    tailY[0] = y;
    for (int i = 1; i < nTail; i++) {
        int tempX = tailX[i], tempY = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = tempX;
        prevY = tempY;
    }

    // Move the snake
    switch (dir) {
        case LEFT: x--; break;
        case RIGHT: x++; break;
        case UP: y--; break;
        case DOWN: y++; break;
    }

    // Wall collision
    if (x < 0 || x >= width || y < 0 || y >= height) {
        gameOver = true;
        return;
    }

    // Tail collision
    for (int i = 0; i < nTail; i++) {
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;
    }

    // Fruit eaten
    if (x == fruitX && y == fruitY) {
        score += 10;
        nTail++;

        // New fruit position (not on tail)
        bool valid;
        do {
            valid = true;
            fruitX = rand() % width;
            fruitY = rand() % height;
            for (int i = 0; i < nTail; i++) {
                if (fruitX == tailX[i] && fruitY == tailY[i]) {
                    valid = false;
                    break;
                }
            }
        } while (!valid);
    }
}

// Show game over screen
void ShowGameOverScreen() {
    system("cls");
    cout << "########################" << endl;
    cout << "#      GAME OVER       #" << endl;
    cout << "#   Your score: " << score;
    if (score < 100) cout << "  ";
    else if (score < 1000) cout << " ";
    cout << "     #" << endl;
    cout << "########################" << endl;
    cout << "Press any key to exit..." << endl;
    _getch(); // Wait for user
}

// Main function
int main() {
    // Resize console for better display
    SMALL_RECT windowSize = {0, 0, 40, 30};
    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);

    Setup();

    // Hide cursor
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hConsole, &cursorInfo);

    while (!gameOver) {
        Draw();
        Input();
        Logic();
        Sleep(150);  // Game speed
    }

    ShowGameOverScreen();
    return 0;
}
