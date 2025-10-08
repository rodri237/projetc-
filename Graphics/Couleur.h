#pragma once
#include <SDL3/SDL.h>

namespace nkentseu {
namespace graphics {

    struct Color {
        Uint8 r, g, b, a;
        Color() : r(0), g(0), b(0), a(255) {}
        Color(Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha = 255)
            : r(red), g(green), b(blue), a(alpha) {}

        operator SDL_Color() const {
            SDL_Color c{r, g, b, a};
            return c;
        }

        static Color White;
        static Color Black;
    };

    // Définition des couleurs statiques
    inline Color Color::White = Color(255, 255, 255, 255);
    inline Color Color::Black = Color(0, 0, 0, 255);

} // namespace graphics
} // namespace nkentseu