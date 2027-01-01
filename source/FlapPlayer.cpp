#include "FlapPlayer.h"
#include <cmath>

static const float GRAVITY = 1800.f, JUMP_SPEED = -600.f, JUMP_BOOST = 120.f;

void FlapPlayer::Reset()
{
	y = 480.f;
	velocityY = boost = angle = 0.f;
}

void FlapPlayer::Jump()
{
	velocityY = JUMP_SPEED;
	boost = JUMP_BOOST;
}

void FlapPlayer::Update(float dt)
{
	velocityY += GRAVITY * dt;
	y += velocityY * dt;
	angle += (90.f + boost * 2.f) * dt;
	boost = std::fmax(0.f, boost - 200.f * dt);
}

void FlapPlayer::Render(SDL_Renderer* renderer) const
{
	const float rad = angle * 3.14159265f / 180.f;
	const float c = std::cos(rad), s = std::sin(rad), h = SIZE / 2.f;
	const float corners[4][2] = { { -h, -h },{ h, -h },{ h, h },{ -h, h } };

	SDL_Vertex v[4] = {};
	for (int i = 0; i < 4; i++)
	{
		v[i].position.x = X + h + corners[i][0] * c - corners[i][1] * s;
		v[i].position.y = y + h + corners[i][0] * s + corners[i][1] * c;
		v[i].color = { 1.f, 1.f, 1.f, 1.f };
	}
	const int indices[6] = { 0, 1, 2, 0, 2, 3 };
	SDL_RenderGeometry(renderer, nullptr, v, 4, indices, 6);
}
