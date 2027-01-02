#include "Gameplay.h"

void Gameplay::SaveScore()
{
	// Se implementará con el sistema de ranking
}

void Gameplay::LoadLevelFromFile(std::string path)
{
	// Se implementará cuando conectemos la selección de minijuegos
}

void Gameplay::OnEnter()
{
	activeMinigame = new ColorReflexGame();
	//activeMinigame = new FlapGame();
	activeMinigame->Start();
}

void Gameplay::OnExit()
{
	delete activeMinigame;
	activeMinigame = nullptr;

	delete hud;
	hud = nullptr;

	Scene::OnExit();
}

void Gameplay::Update()
{
	if (activeMinigame == nullptr)
		return;

	activeMinigame->Update();
}

void Gameplay::Render()
{
	if (activeMinigame == nullptr)
		return;

	activeMinigame->Render();
}
