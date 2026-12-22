#pragma once

#include <raylib.h>

namespace game::engine {

class Canvas {
public:
    Canvas(int width, int height, float scale, int filter);
    Canvas(const Canvas&) = delete;
    Canvas& operator=(const Canvas&) = delete;
    ~Canvas();

    void begin() const;
    void present(float opacity = 1.0F) const;
    void glow(float strength) const;

private:
    RenderTexture2D target_{};
    Shader grade_{};
    Shader glow_{};
    int depthLocation_ = -1;
};

}
