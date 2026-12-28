#pragma once
#include "SceneManager.h"

class MainMenu : public Scene
{
public:
    MainMenu();
    ~MainMenu();

    void OnEnter() override;
    void OnExit() override;
    void Update() override;
    void Render() override;
};