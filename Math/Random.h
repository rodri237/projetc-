#pragma once
#include <random>
#include <cmath>

namespace nkentseu {
namespace math {

    class Random {
    public:
        static int Range(int min, int max) {
            static std::mt19937 rng(std::random_device{}());
            std::uniform_int_distribution<int> dist(min, max);
            return dist(rng);
        }

        static float Range(float min, float max) {
            static std::mt19937 rng(std::random_device{}());
            std::uniform_real_distribution<float> dist(min, max);
            return dist(rng);
        }

        static float Value() {
            return Range(0.0f, 1.0f);
        }

        static float Gaussian(float mean, float stddev) {
            static std::mt19937 rng(std::random_device{}());
            std::normal_distribution<float> dist(mean, stddev);
            return dist(rng);
        }

        // Bruit de Perlin simplifié → fallback avec sinus
        static float Noise(float t) {
            return (std::sin(t) + 1.0f) / 2.0f;
        }

        static float Map(float value, float inMin, float inMax, float outMin, float outMax) {
            return outMin + (outMax - outMin) * ((value - inMin) / (inMax - inMin));
        }
    };

} // namespace math
} // namespace nkentseu
