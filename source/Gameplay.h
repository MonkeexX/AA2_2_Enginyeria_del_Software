#pragma once

#include <iostream>

#include "Scene.h"
#include "Test.h"
#include "TestPlayer.h"
#include "TestAnimObject.h"
#include "TextObject.h"
#include "ColorReflexGame.h"
#include "FlapGame.h"

class HUD;

class Gameplay : public Scene
{
	MiniGame* activeMinigame = nullptr;
	HUD* hud = nullptr;

	void SaveScore();
	void LoadLevelFromFile(std::string path);

public:
	Gameplay() = default;

	void OnEnter() override;

	void OnExit() override;
	
	void Update() override;

	void Render() override;
};