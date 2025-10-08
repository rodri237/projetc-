#include "DemoRandomWalk.h"
#include <algorithm>

namespace nkentseu {
    DemoRandomWalk::DemoRandomWalk(const ApplicationProperties& props)
        : Application(props) {}

    void DemoRandomWalk::Setup() {
        position = math::Vector2(GetWindowWidth() / 2.0f, GetWindowHeight() / 2.0f);
        histogram.resize(GetWindowWidth(), 0);
        Background(graphics::Color::White);
    }

    void DemoRandomWalk::Update(float deltaTime) {
        // rien à faire, tout est géré dans Draw
    }

    void DemoRandomWalk::Draw() {
        Fill(graphics::Color::Black);
        NoStroke();
        Circle(position, 4.0f);

        // ---- Exercice 1: marche 8 directions ----
        int choice = math::Random::Range(0, 7);
        if (choice == 0) position.x++;
        else if (choice == 1) position.x--;
        else if (choice == 2) position.y++;
        else if (choice == 3) position.y--;
        else if (choice == 4) { position.x++; position.y++; }
        else if (choice == 5) { position.x--; position.y--; }
        else if (choice == 6) { position.x++; position.y--; }
        else { position.x--; position.y++; }

        // ---- Exercice 2: attraction vers la souris ----
        math::Vector2 mouse(GetMouseX(), GetMouseY());
        if (math::Random::Value() < 0.3f) {
            if (mouse.x > position.x) position.x++;
            if (mouse.x < position.x) position.x--;
            if (mouse.y > position.y) position.y++;
            if (mouse.y < position.y) position.y--;
        }

        // ---- Exercice 3: histogramme gaussien ----
        int x = (int)math::Random::Gaussian(GetWindowWidth()/2.0f, 60.0f);
        if (x >= 0 && x < (int)histogram.size()) {
            histogram[x]++;
        }
        Background(graphics::Color::White);
        Stroke(graphics::Color::Black);
        for (int i = 0; i < (int)histogram.size(); i++) {
            Line(math::Vector2(i, GetWindowHeight()),
                 math::Vector2(i, GetWindowHeight() - histogram[i]));
        }

        // Limites écran
        position.x = std::max(0.0f, std::min(position.x, (float)GetWindowWidth()));
        position.y = std::max(0.0f, std::min(position.y, (float)GetWindowHeight()));
    }
}