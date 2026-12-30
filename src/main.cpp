#include "core/Application.h"

int main() {
    int windowWidth = 1200;
    int windowHeight = 1000;

    Application app(windowWidth, windowHeight);
    app.run();
}
