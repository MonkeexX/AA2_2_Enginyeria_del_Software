#include "SceneManager.h"

class Ranking : public Scene
{
public:
	Ranking();
	void OnEnter() override;
	void OnExit() override;
	void Update() override;
	void Render() override;
};
