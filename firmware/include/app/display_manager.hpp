#pragma once

namespace fleet {

class DisplayManager {
public:
    bool begin();
    void renderDiagnosticPattern();

private:
    void drawColorBars();
    void drawCoordinateFrame();
};

} // namespace fleet
