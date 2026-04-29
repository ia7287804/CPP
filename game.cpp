#include <iostream>
#include <vector>
#include <conio.h>
#include <windows.h>

using namespace std;

const int width = 20;
const int height = 15;
int planePos = width / 2;
int score = 0;
bool gameOver = false;

struct Meteor {
    int x, y;
};

vector<Meteor> meteors;

void Draw() {
    system("cls"); // Clears the terminal screen
    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (j == 0) cout << "#"; // Left wall
            
            bool isMeteor = false;
            for (auto& m : meteors) {
                if (m.x == j && m.y == i) {
                    cout << "*"; // Meteor
                    isMeteor = true;
                    break;
                }
            }

            if (!isMeteor) {
                if (i == height - 1 && j == planePos) cout << "A"; // Your Plane
                else cout << "."; // Empty Space
            }

            if (j == width - 1) cout << "#"; // Right wall
        }
        cout << endl;
    }

    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;
    cout << "SCORE: " << score << " | Press 'A' or 'D' to move!" << endl;
}

void Update() {
    // Move meteors down
    for (int i = 0; i < meteors.size(); i++) {
        meteors[i].y++;
        // Collision check
        if (meteors[i].y == height - 1 && meteors[i].x == planePos) {
            gameOver = true;
        }
    }

    // Remove off-screen meteors
    if (!meteors.empty() && meteors[0].y >= height) {
        meteors.erase(meteors.begin());
        score++;
    }

    // Spawn new meteors
    if (rand() % 5 == 0) {
        meteors.push_back({rand() % width, 0});
    }
}

int main() {
    while (!gameOver) {
        if (_kbhit()) {
            switch (_getch()) {
                case 'a': if (planePos > 0) planePos--; break;
                case 'd': if (planePos < width - 1) planePos++; break;
            }
        }
        Update();
        Draw();
        Sleep(100); // Controls game speed
    }
    cout << "GAME OVER! Final Score: " << score << endl;
    return 0;
}