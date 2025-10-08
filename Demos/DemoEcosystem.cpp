#include "DemoEcosystem.h"
#include <algorithm>

namespace nkentseu {
    DemoEcosystem::DemoEcosystem(const ApplicationProperties& props)
        : Application(props) {}

    void DemoEcosystem::Setup() {
        Background(graphics::Color::White);
        for (int i = 0; i < 50; i++) {
            Creature c;
            c.position = math::Vector2(
                math::Random::Range(0.0f, (float)GetWindowWidth()),
                math::Random::Range(0.0f, (float)GetWindowHeight()));
            c.type = math::Random::Range(0, 2);
            c.tx = math::Random::Range(0.0f, 1000.0f);
            c.ty = math::Random::Range(0.0f, 1000.0f);
            c.velocity = math::Vector2(0,0);
            if (c.type == 0) { c.color = graphics::Color(255,200,0,255); c.size=3.0f; }
            else if (c.type == 1) { c.color = graphics::Color(0,180,0,255); c.size=5.0f; }
            else { c.color = graphics::Color(100,100,100,255); c.size=2.0f; }
            creatures.push_back(c);
        }
    }

    void DemoEcosystem::Update(float deltaTime) {
        for (auto& creature : creatures) UpdateCreature(creature, deltaTime);
    }

    void DemoEcosystem::UpdateCreature(Creature& creature, float deltaTime) {
        for (const auto& other : creatures) {
            if (&creature == &other) continue;
            float dist = (creature.position - other.position).Magnitude();
            if (dist < 20.0f) {
                creature.velocity = creature.velocity +
                    (creature.position - other.position).Normalized() * 0.05f;
            } else if (dist < 100.0f) {
                creature.velocity = creature.velocity +
                    (other.position - creature.position).Normalized() * 0.01f;
            }
        }
        creature.position = creature.position + creature.velocity;
        if (creature.position.x < 0 || creature.position.x > GetWindowWidth()) {
            creature.velocity.x = -creature.velocity.x;
            creature.position.x = std::max(0.0f, std::min(creature.position.x, (float)GetWindowWidth()));
        }
        if (creature.position.y < 0 || creature.position.y > GetWindowHeight()) {
            creature.velocity.y = -creature.velocity.y;
            creature.position.y = std::max(0.0f, std::min(creature.position.y, (float)GetWindowHeight()));
        }
    }

    void DemoEcosystem::Draw() {
        Fill(graphics::Color(255,255,255,10));
        NoStroke();
        Rect(math::Vector2(0,0), math::Vector2(GetWindowWidth(), GetWindowHeight()));
        for (const auto& creature : creatures) {
            Fill(creature.color);
            NoStroke();
            Circle(creature.position, creature.size);
        }
    }
}