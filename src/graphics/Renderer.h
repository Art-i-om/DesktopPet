#pragma once

#include "../pet/Pet.h"

class Renderer {
public:
    Renderer();

    void render(
        const Pet& pet,
        Camera& camera,
        float aspectRatio
    );

private:
    Color petColor = Color::from_hex(0xC1D3C5);
    Shader petShader;
    Model petModel;
};
