#pragma once

#include <Arduino_GFX_Library.h>

namespace fleet {

class DisplayManager {
public:
    bool begin();
    void renderDiagnosticPattern();
    const char* controllerName() const;

private:
    void drawColorBars();
    void drawCoordinateFrame();

    Arduino_GFX* gfx_ = nullptr;
    const char* controllerName_ = "UNKNOWN";
};

} // namespace fleet
