#include <iostream>
#include <vector>
#include <string>
#include <conio.h>
#include <windows.h>
using namespace std;

struct coordinate {
    int x, y;
};

struct window_size {
    int width, height;
    window_size(int w, int h) : width(w), height(h) {}
};

enum direction {
    initialize = 0,
    up, down, left, rigth
};

// Variáveis globais
bool game_over;
direction dir;
coordinate head;
coordinate food;
vector<coordinate> snake;
int score;
window_size window(20, 20);

// Funções
void setup() {
    game_over = false;
    dir = initialize;
    head = { window.width / 2, window.height / 2 };
    food = { rand() % window.width, rand() % window.height };
    score = 0;
    snake.clear();
}

void draw() {
    system("cls");

    // Top border
    for (int i = 0; i < window.width + 2; i++) cout << "-";
    cout << endl;

    for (int i = 0; i < window.height; i++) {
        for (int j = 0; j < window.width; j++) {
            if (j == 0) cout << "|";

            if (head.x == j && head.y == i) {
                cout << "@";
            }
            else if (food.x == j && food.y == i) {
                cout << "*";
            }
            else {
                bool printed = false;
                for (const auto& segment : snake) {
                    if (segment.x == j && segment.y == i) {
                        cout << "o";
                        printed = true;
                        break;
                    }
                }
                if (!printed) cout << " ";
            }

            if (j == window.width - 1) cout << "|";
        }
        cout << endl;
    }

    // Bottom border
    for (int i = 0; i < window.width + 2; i++) cout << "-";
    cout << endl;

    cout << "Score: " << score << endl;
}

void input() {
    if (_kbhit()) {
        switch (_getch()) {
        case 'a':
            dir = direction::left;
            break;
        case 'd':
            dir = direction::rigth;
            break;
        case 'w':
            dir = direction::up;
            break;
        case 's':
            dir = direction::down;
            break;
        case 'x':
            game_over = true;
            break;
        }
    }
}

void logic() {
    coordinate prev = head;
    coordinate prev2;

    for (int i = 0; i < snake.size(); i++) {
        prev2 = snake[i];
        snake[i] = prev;
        prev = prev2;
    }

    switch (dir) {
    case direction::left:
        head.x--;
        break;
    case direction::rigth:
        head.x++;
        break;
    case direction::up:
        head.y--;
        break;
    case direction::down:
        head.y++;
        break;
    }

    // Game over if hit wall
    if (head.x >= window.width || head.x < 0 || head.y >= window.height || head.y < 0)
        game_over = true;

    // Game over if hit itself
    for (const auto& segment : snake) {
        if (segment.x == head.x && segment.y == head.y)
            game_over = true;
    }

    // Ate food
    if (head.x == food.x && head.y == food.y) {
        score += 10;
        food.x = rand() % window.width;
        food.y = rand() % window.height;
        snake.push_back({ -1, -1 }); // adicionar nova parte (posição atualizada na próxima lógica)
    }
}

int main() {
    setup();

    while (!game_over) {
        draw();
        input();
        logic();
        Sleep(100); // Delay de 100ms
    }

    cout << "Game Over! Score final: " << score << endl;
    cin.get();
    return 0;
}
