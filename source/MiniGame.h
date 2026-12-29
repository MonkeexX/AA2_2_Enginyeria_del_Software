#include "GameState.h"
#include <string>

class Minigame
{
protected:
	float score;
	GameState state;
	std::string playerName;
	//TODO: Apply HUD
	// HUD* hud;
	int seconds, minutes;

public:
	Minigame();
	~Minigame();
	void Start();
	void Update();
	void Resume();
	void Finish();
	void AddScore(float points);
	float GetScore();
	GameState GetState();
	void UpdateHUD();
	void AddSeconds();
	void AddMinute();
	void ResetSeconds();
};