#include "MiniGame.h"
#include "RotatingLog.h"
#include "Apple.h"
#include "Knife.h"

class KnifeThrowGame : public MiniGame
{
	int knifesRemaining, knivesThrown;
	float difficulty;


public:
	void Update();
	void ThrowKnife();
	void CheckVictory();
	void CheckGameOver();
	void UpdateHUD();
};