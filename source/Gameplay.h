#pragma once

#include <iostream>

#include "Scene.h"
#include "Test.h"
#include "TestPlayer.h"
#include "TestAnimObject.h"
#include "TextObject.h"
#include "ColorReflexGame.h"

class MiniGame;
class HUD;

class Gameplay : public Scene
{
	ColorReflexGame* activeMinigame = nullptr;
	HUD* hud;

	void SaveScore();
	void LoadLevelFromFile(std::string path);

public:
	Gameplay() = default;

	void OnEnter() override;

	void OnExit() override;
	
	void Update() override;

	void Render() override;
};