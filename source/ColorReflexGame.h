#include "MiniGame.h"
#include "ColorBackground.h"

class ColorReflexGame : public Minigame
{
	float reactionTime, waitTime, elapsedTime;
	bool waitingTime;
	ColorBackground background;

public:
	void Update();
	void ChangeColor();
	void RegisterReaction();
	void CheckReaction();
	void UpdateHUD();
};