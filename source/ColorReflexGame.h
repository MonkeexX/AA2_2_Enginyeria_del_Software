#pragma once

#include "MiniGame.h"
#include "ColorBackground.h"

class ColorReflexGame : public MiniGame
{
	float reactionTime, waitTime, elapsedTime;
	bool waitingTime, previousClick, clickedThisFrame;
	
	int roundsCompleted;

	Uint64 phaseStartTime;
	Uint64 reactionStartTime;
	
	ColorBackground background;

	void StartNextRound();

public:
	ColorReflexGame();

	void Start() override;
	void Update() override;
	void Render();

	void ChangeColor();
	void RegisterReaction();
	void CheckReaction();
	void UpdateHUD();
};