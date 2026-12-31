#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
using namespace std;

const int ROWS = 10;
const int COLS = 10;

void clearScreen() {
    cout << "\033[2J\033[H";
}

bool isPlatform(int x, int y) {
    if (y == 9) return true;                         // floor
    if (y == 7 && x >= 2 && x <= 4) return true;     // platform 1
    if (y == 5 && x >= 5 && x <= 7) return true;     // platform 2
    if (y == 3 && x >= 7 && x <= 9) return true;     // platform 3
    return false;
}

bool isObstacle(int x, int y) {
    return (x == 3 && y == 8) || (x == 6 && y == 8);
}

void drawGrid(int playerX, int playerY, int goalX, int goalY,
              int moves, int lives, int score, bool grounded) {
    clearScreen();
    cout << "==============================\n";
    cout << " PIXELFORGE - WEEK 3\n";
    cout << "==============================\n";
    cout << "Lives: " << lives << "  Score: " << score
         << "  Moves: " << moves << "\n";
    cout << "Grounded: " << (grounded ? "Yes" : "No") << "\n\n";

    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            if (x == playerX && y == playerY) cout << "@ ";
            else if (x == goalX && y == goalY) cout << "G ";
            else if (isPlatform(x, y) || isObstacle(x, y)) cout << "# ";
            else cout << ". ";
        }
        cout << "\n";
    }
    cout << "\nA/D Move | W Jump | S Wait | Q Quit\n";
}

int main() {
    int playerX = 0, playerY = 8;
    int goalX = 8, goalY = 2;
    int moves = 0, lives = 3, score = 0;
    int velocityY = 0;
    const int gravity = 1;

    while (true) {
        bool grounded = isPlatform(playerX, playerY + 1);
        drawGrid(playerX, playerY, goalX, goalY, moves, lives, score, grounded);

        if (playerX == goalX && playerY == goalY) {
            cout << "\nYou Win in " << moves << " moves!\n";
            break;
        }
        if (lives <= 0) {
            cout << "\nGame Over!\n";
            break;
        }

        char input;
        cout << "Enter move: ";
        cin >> input;
        moves++;

        if (input == 'q' || input == 'Q') break;
        if ((input == 'a' || input == 'A') && playerX > 0 &&
            !isPlatform(playerX - 1, playerY)) playerX--;
        if ((input == 'd' || input == 'D') && playerX < COLS - 1 &&
            !isPlatform(playerX + 1, playerY)) playerX++;
        if ((input == 'w' || input == 'W') && grounded) velocityY = -2;

        // Gravity tick
        if (velocityY != 0 || !isPlatform(playerX, playerY + 1)) {
            int step = (velocityY < 0 ? -1 : 1);
            int steps = abs(velocityY == 0 ? gravity : velocityY);

            for (int i = 0; i < steps; i++) {
                if (isPlatform(playerX, playerY + step)) {
                    velocityY = 0;
                    break;
                }
                playerY += step;
            }

            if (velocityY < 0) velocityY += gravity;
            else if (!isPlatform(playerX, playerY + 1))
                velocityY = min(velocityY + gravity, 2);
        }

        if (isObstacle(playerX, playerY)) {
            lives--;
            playerX = 0;
            playerY = 8;
            velocityY = 0;
        }

        this_thread::sleep_for(chrono::milliseconds(150)); // tick rate
    }
    return 0;
}
