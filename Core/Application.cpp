#include "Application.h"
#include <iostream>
#include <chrono>
#include <cmath>
#include <SDL3/SDL.h>
#include "Math/Vector2.h"

namespace nkentseu {

    Application::Application(const ApplicationProperties& props)
        : m_props(props),
          m_window(nullptr),
          m_renderer(nullptr),
          m_running(false),
          m_width(props.width),
          m_height(props.height),
          m_mouseX(0),
          m_mouseY(0) {}

    Application::~Application() {
        if (m_renderer) SDL_DestroyRenderer(m_renderer);
        if (m_window) SDL_DestroyWindow(m_window);
        SDL_Quit();
    }

    void Application::Run() {
        if (SDL_Init(SDL_INIT_VIDEO) != 0) {
            std::cerr << "Erreur SDL_Init: " << SDL_GetError() << std::endl;
            return;
        }

        // SDL3: pas de position x/y, juste w/h et flags
        m_window = SDL_CreateWindow(
            m_props.title.c_str(),
            m_props.width,
            m_props.height,
            SDL_WINDOW_RESIZABLE
        );

        if (!m_window) {
            std::cerr << "Erreur SDL_CreateWindow: " << SDL_GetError() << std::endl;
            return;
        }

        SDL_RendererConfig config = {0};
        config.flags = SDL_RENDERER_ACCELERATED;
        m_renderer = SDL_CreateRenderer(m_window, &config);

        if (!m_renderer) {
            std::cerr << "Erreur SDL_CreateRenderer: " << SDL_GetError() << std::endl;
            return;
        }

        m_running = true;
        Setup();

        auto lastTime = std::chrono::high_resolution_clock::now();

        while (m_running) {
            SDL_Event e;
            while (SDL_PollEvent(&e)) {
                if (e.type == SDL_EVENT_QUIT) {
                    m_running = false;
                } else if (e.type == SDL_EVENT_MOUSE_MOTION) {
                    m_mouseX = e.motion.x;
                    m_mouseY = e.motion.y;
                }
            }

            auto now = std::chrono::high_resolution_clock::now();
            std::chrono::duration<float> delta = now - lastTime;
            lastTime = now;

            Update(delta.count());
            Draw();

            SDL_RenderPresent(m_renderer);
        }
    }

    void Application::Background(const SDL_Color& color) {
        SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
        SDL_RenderClear(m_renderer);
    }

    void Application::Fill(const SDL_Color& color) {
        SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
    }

    void Application::NoStroke() {
        // rien pour l’instant
    }

    void Application::Stroke(const SDL_Color& color) {
        SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
    }

    void Application::Circle(const math::Vector2& pos, float radius) {
        int x0 = (int)pos.x;
        int y0 = (int)pos.y;
        for (int w = -radius; w <= radius; w++) {
            for (int h = -radius; h <= radius; h++) {
                if (w*w + h*h <= radius*radius) {
                    SDL_RenderDrawPoint(m_renderer, x0 + w, y0 + h);
                }
            }
        }
    }

    void Application::Rect(const math::Vector2& pos, const math::Vector2& size) {
        SDL_FRect rect{ pos.x, pos.y, size.x, size.y };
        SDL_RenderFillRect(m_renderer, &rect);
    }

    void Application::Line(const math::Vector2& p1, const math::Vector2& p2) {
        SDL_RenderDrawLine(m_renderer, (int)p1.x, (int)p1.y, (int)p2.x, (int)p2.y);
    }

}