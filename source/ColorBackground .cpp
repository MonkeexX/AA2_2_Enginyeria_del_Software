#include "ColorBackground.h"
#include "RenderManager.h"
#include "ColorReflexGame.h"
#include <cstdlib>

ColorBackground::ColorBackground()
{
	// Color inicial: rojo
	color = { 220, 40, 40, 255 };
}

void ColorBackground::ChangeColor()
{
    int r, g, b;
    int brightness;

    do
    {
        r = std::rand() % 256;
        g = std::rand() % 256;
        b = std::rand() % 256;

        // Calculamos la luminosidad aproximada del color.
        brightness = static_cast<int>(
            0.2126 * r +
            0.7152 * g +
            0.0722 * b
            );

    } while (brightness < 35 || brightness > 115);

    color = {
        static_cast<Uint8>(r),
        static_cast<Uint8>(g),
        static_cast<Uint8>(b),
        255
    };
}

void ColorBackground::ResetColor()
{
    color = { 220, 40, 40, 255 };
}

SDL_Color ColorBackground::GetColor()
{
    return color;
}

void ColorBackground::Render()
{
    SDL_Renderer* renderer = RM->GetRenderer();

    if (renderer == nullptr)
        return;

    SDL_SetRenderDrawColor(
        renderer,
        color.r,
        color.g,
        color.b,
        color.a
    );

    SDL_FRect backgroundRect = {
        0.0f,
        0.0f,
        static_cast<float>(RM->WINDOW_WIDTH),
        static_cast<float>(RM->WINDOW_HEIGHT)
    };

    SDL_RenderFillRect(renderer, &backgroundRect);
}