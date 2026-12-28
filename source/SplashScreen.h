#include "SceneManager.h"

class SplashScreen : public Scene
{
public:
	SplashScreen();
	void OnEnter() override;
	void OnExit() override;
	void Update() override;
	void Render() override;
};