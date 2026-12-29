#pragma once

#include <iostream>

#include "Scene.h"
#include "Test.h"
#include "TestPlayer.h"
#include "TestAnimObject.h"
#include "TextObject.h"

class MiniGame;
class HUD;

class Gameplay : public Scene
{
	MiniGame* activeMinigame;
	HUD* hud;

	void SaveScore();
	void LoadLevelFromFile(std::string path);

public:
	Gameplay() = default;

	void OnEnter() override
	{
		//_objects.push_back(new TestPlayer());
		_objects.push_back(new TestAnimObject());
		_ui.push_back(new TextObject("Hola"));
	}

	void OnExit() override { Scene::OnExit(); }
	
	void Update() override { Scene::Update(); }

	void Render() override { Scene::Render(); }
};