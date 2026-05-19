#ifndef SNAKE_H
#define SNAKE_H

#include <vector>
#include <utility>

enum Direction { UP, DOWN, LEFT, RIGHT };

class SnakeGame {
private:
    int width, height;
    std::vector<std::pair<int,int>> snake;
    std::pair<int,int> food;
    Direction dir;
    bool gameOver;
    int score;

    void generateFood();

public:
    SnakeGame(int w = 20, int h = 15);
    void reset();
    void move();
    void changeDirection(Direction newDir);

    std::vector<std::pair<int,int>> getSnake() const { return snake; }
    std::pair<int,int> getFood() const { return food; }
    bool isGameOver() const { return gameOver; }
    int getScore() const { return score; }
};

#endif