#include "DemoPerlinWalk.h"

namespace nkentseu {
    DemoPerlinWalk::DemoPerlinWalk(const ApplicationProperties& props)
        : Application(props), tx(0.0f), ty(10000.0f) {}

    void DemoPerlinWalk::Setup() {
        position = math::Vector2(GetWindowWidth()/2.0f, GetWindowHeight()/2.0f);
        Background(graphics::Color::White);
    }

    void DemoPerlinWalk::Update(float deltaTime) {}

    void DemoPerlinWalk::Draw() {
        Fill(graphics::Color::Black);
        NoStroke();
        Circle(position, 4.0f);

        float noiseX = math::Random::Noise(tx);
        float noiseY = math::Random::Noise(ty);

        position.x = math::Random::Map(noiseX, 0.0f, 1.0f, 0.0f, (float)GetWindowWidth());
        position.y = math::Random::Map(noiseY, 0.0f, 1.0f, 0.0f, (float)GetWindowHeight());

        // ---- Exercice 4: modifier tx, ty ----
        tx += 0.05f;
        ty += 0.02f;
    }
}