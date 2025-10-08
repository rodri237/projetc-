#pragma once

#include <SDL3/SDL.h>
#include <string>

namespace nkentseu {

    struct ApplicationProperties {
        std::string title = "TP RihenNatural Code";
        int width = 800;
        int height = 600;
    };

    class Application {
    public:
        Application(const ApplicationProperties& props);
        virtual ~Application();

        void Run();

        int GetWindowWidth() const { return m_width; }
        int GetWindowHeight() const { return m_height; }
        int GetMouseX() const { return m_mouseX; }
        int GetMouseY() const { return m_mouseY; }

    protected:
        virtual void Setup() = 0;
        virtual void Update(float deltaTime) = 0;
        virtual void Draw() = 0;

        void Background(const SDL_Color& color);
        void Fill(const SDL_Color& color);
        void NoStroke();
        void Stroke(const SDL_Color& color);
        void Circle(const struct math::Vector2& pos, float radius);
        void Rect(const struct math::Vector2& pos, const struct math::Vector2& size);
        void Line(const struct math::Vector2& p1, const struct math::Vector2& p2);

    private:
        ApplicationProperties m_props;
        SDL_Window* m_window;
        SDL_Renderer* m_renderer;
        bool m_running;
        int m_width, m_height;
        int m_mouseX, m_mouseY;

    protected:
        SDL_Renderer* Renderer() { return m_renderer; }
    };

} // namespace nkentseu