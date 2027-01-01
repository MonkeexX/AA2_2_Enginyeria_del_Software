#pragma once

#include "GameState.h"
#include <string>

class MiniGame
{
protected:
	float score;
	GameState state;
	std::string playerName;
	//TODO: Apply HUD
	// HUD* hud;
	int seconds, minutes;

public:
	MiniGame();
	virtual ~MiniGame();

	virtual void Start();
	virtual void Update();
	virtual void Render() = 0;

	void Pause();
	void Resume();
	void Finish();

	void AddScore(float points);
	float GetScore() const;

	GameState GetState() const;

	virtual void UpdateHUD();

	void AddSeconds();
	void AddMinute();
	void ResetSeconds();
};