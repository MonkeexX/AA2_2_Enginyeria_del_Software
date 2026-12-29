#include "ColorBackground.h"
#include "RenderManager.h"
#include "ColorReflexGame.h"

ColorBackground::ColorBackground()
{
	// Color inicial: rojo
	color = { 220, 40, 40, 255 };
}

void ColorBackground::ChangeColor()
{
    // Color de reacción: verde.
    color = { 40, 200, 80, 255 };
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