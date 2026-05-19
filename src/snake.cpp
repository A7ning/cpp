#include "snake.h"
#include <cstdlib>
#include <ctime>

SnakeGame::SnakeGame(int w, int h) : width(w), height(h) {
    std::srand(std::time(nullptr));
    reset();
}

void SnakeGame::reset() {
    snake.clear();
    snake.emplace_back(width / 2, height / 2);
    snake.emplace_back(width / 2 - 1, height / 2);
    snake.emplace_back(width / 2 - 2, height / 2);

    dir = RIGHT;
    gameOver = false;
    score = 0;
    generateFood();
}

void SnakeGame::generateFood() {
    int x, y;
    bool onSnake;
    do {
        onSnake = false;
        x = std::rand() % width;
        y = std::rand() % height;
        for (auto& part : snake) {
            if (part.first == x && part.second == y) {
                onSnake = true;
                break;
            }
        }
    } while (onSnake);
    food = {x, y};
}

void SnakeGame::move() {
    if (gameOver) return;

    auto head = snake.front();
    int x = head.first;
    int y = head.second;

    switch (dir) {
        case UP:    y--; break;
        case DOWN:  y++; break;
        case LEFT:  x--; break;
        case RIGHT: x++; break;
    }

    
    if (x < 0 || x >= width || y < 0 || y >= height) {
        gameOver = true;
        return;
    }

    
    for (size_t i = 0; i < snake.size(); ++i) {
        if (snake[i].first == x && snake[i].second == y) {
            gameOver = true;
            return;
        }
    }

    snake.insert(snake.begin(), {x, y});

    
    if (x == food.first && y == food.second) {
        score += 10;
        generateFood();
    } else {
        snake.pop_back();  
    }
}

void SnakeGame::changeDirection(Direction newDir) {
    if ((dir == UP && newDir == DOWN) ||
        (dir == DOWN && newDir == UP) ||
        (dir == LEFT && newDir == RIGHT) ||
        (dir == RIGHT && newDir == LEFT)) {
        return;
    }
    dir = newDir;
}