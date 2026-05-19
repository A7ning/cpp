#include "snake.h"
#include "ftxui/component/screen_interactive.hpp"
#include "ftxui/component/component.hpp"
#include "ftxui/dom/elements.hpp"
#include <string>
#include <chrono>
#include <thread>

using namespace ftxui;

int main() {
    SnakeGame game(20, 15);
    auto screen = ScreenInteractive::FitComponent();
    bool quit = false;

    auto component = Renderer([&] {
        std::vector<Element> rows;
        for (int y = 0; y < 15; ++y) {
            std::string line;
            for (int x = 0; x < 20; ++x) {
                bool isSnakeCell = false;
                for (auto& p : game.getSnake()) {
                    if (p.first == x && p.second == y) {
                        isSnakeCell = true;
                        break;
                    }
                }
                if (isSnakeCell)
                    line += "■";
                else if (game.getFood().first == x && game.getFood().second == y)
                    line += "●";
                else
                    line += " ";
            }
            rows.push_back(text(line));
        }
        rows.push_back(text("Score: " + std::to_string(game.getScore())));
        if (game.isGameOver())
            rows.push_back(text("Game Over! R=restart Q=quit") | color(Color::Red));
        else
            rows.push_back(text("Arrow keys move") | color(Color::GrayDark));

        return vbox(rows) | border;
    });

    component |= CatchEvent([&](Event event) {
    if (event == Event::ArrowUp) game.changeDirection(UP);
    else if (event == Event::ArrowDown) game.changeDirection(DOWN);
    else if (event == Event::ArrowLeft) game.changeDirection(LEFT);
    else if (event == Event::ArrowRight) game.changeDirection(RIGHT);
    else if (event == Event::Character('q') || event == Event::Escape) {
        quit = true;
        screen.Exit();
    }
    else if (event == Event::Character('r') && game.isGameOver()) {
        game.reset();
    }
    return false;
});

std::thread([&]{
    while (!quit) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        if (!game.isGameOver()) {
            game.move();
            screen.PostEvent(Event::Custom);
        }
    }
}).detach();

    screen.Loop(component);
    return 0;
}