#include "Snake.h"
#include "ftxui/component/screen_interactive.hpp"
#include "ftxui/component/component.hpp"
#include "ftxui/dom/elements.hpp"
#include <string>

using namespace ftxui;

int main() {
    SnakeGame game(20, 15);
    auto screen = ScreenInteractive::FitComponent();

    auto component = Renderer([&] {
        std::vector<Element> rows;
        for (int y = 0; y < 15; ++y) {
            std::string line;
            for (int x = 0; x < 20; ++x) {
                bool isSnake = false;
                for (auto& p : game.getSnake()) {
                    if (p.first == x && p.second == y) {
                        isSnake = true;
                        break;
                    }
                }
                if (isSnake) line += "■";
                else if (game.getFood().first == x && game.getFood().second == y) line += "●";
                else line += " ";
            }
            rows.push_back(text(line));
        }
        rows.push_back(text("Score: " + std::to_string(game.getScore())));
        if (game.isGameOver()) rows.push_back(text("Game Over! R=restart Q=quit") | color(Color::Red));
        else rows.push_back(text("Arrow keys move") | color(Color::GrayDark));
        return vbox(rows) | border;
    });

    component |= CatchEvent([&](Event event) {
        if (event == Event::ArrowUp) { game.changeDirection(UP); return true; }
        if (event == Event::ArrowDown) { game.changeDirection(DOWN); return true; }
        if (event == Event::ArrowLeft) { game.changeDirection(LEFT); return true; }
        if (event == Event::ArrowRight) { game.changeDirection(RIGHT); return true; }
        if (event == Event::Character('q') || event == Event::Escape) { screen.Exit(); return true; }
        if (event == Event::Character('r') && game.isGameOver()) { game.reset(); return true; }
        if (event == Event::Custom && !game.isGameOver()) { game.move(); return true; }
        return false;
    });

    component |= AddRepeatedly(100, [&] { screen.PostEvent(Event::Custom); });

    screen.Loop(component);
    return 0;
}