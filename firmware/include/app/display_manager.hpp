#pragma once

#include <Arduino_GFX_Library.h>

namespace fleet {

class DisplayManager {
public:
    bool begin();
    void renderDiagnosticPattern();
    const char* controllerName() const;\n    bool initialized() const;\n    bool backlightEnabled() const;

private:
    void drawColorBars();
    void drawCoordinateFrame();

    Arduino_GFX* gfx_ = nullptr;
    const char* controllerName_ = "UNKNOWN";\n    bool initialized_ = false;\n    bool backlightEnabled_ = false;
};

} // namespace fleet
