#include "MiniGame.h"
#include "ColorReflexGame.h"

MiniGame::MiniGame() :
	score(0.0f),
	state(GameState::NONE),
	playerName("Player"),
	seconds(0),
	minutes(0)
{
}

MiniGame::~MiniGame()
{
}

void MiniGame::Start()
{
	score = 0.0f;
	seconds = 0;
	minutes = 0;
	state = GameState::GAMEPLAY;
}

void MiniGame::Update()
{
	// La clase base no implementa mecanicas especificas.
}

void MiniGame::Pause()
{
	if (state == GameState::GAMEPLAY)
		state == GameState::PAUSE;
}

void MiniGame::Resume()
{
	if (state == GameState::PAUSE)
		state == GameState::GAMEPLAY;
}

void MiniGame::Finish()
{
	state = GameState::FINISH;
}

void MiniGame::AddScore(float points)
{
	if (state == GameState::GAMEPLAY && points > 0.0f)
		score += points;
}

float MiniGame::GetScore() const
{
	return score;
}

GameState MiniGame::GetState() const
{
	return state;
}

void MiniGame::UpdateHUD()
{
	// Se implementará cuando creemos el HUD
}

void MiniGame::AddSeconds()
{
	seconds++;

	if (seconds >= 60)
	{
		seconds = 0;
		AddMinute();
	}
}

void MiniGame::AddMinute()
{
	minutes++;
}

void MiniGame::ResetSeconds()
{
	seconds = 0;
}
