#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include <raylib.h>

namespace game::engine {

enum class Weather { Clear, Cloudy, Rain, Snow, Fog };

struct Sky {
    Camera3D camera{};
    std::vector<Vector2> lamps;
    std::vector<Rectangle> roofs;
    bool warm = false;
    bool cold = false;
    std::vector<Rectangle> snowfall{};
};

class Atmosphere {
public:
    explicit Atmosphere(const std::filesystem::path& assetDirectory);

    void draw(float time, const Sky& sky) const;
    void sky(float time) const;
    void indoor(const std::vector<Vector2>& lamps) const;
    float night() const;
    bool snowing() const { return weather() == Weather::Snow; }

private:
    void precipitation(float time, const Sky& sky, bool snow, bool zoned = false) const;
    float hour() const;
    Weather weather() const;

    float fixedHour_ = -1.0F;
    std::string fixedWeather_;
};

}
