#include <string>
#include <utility>
#include <map>

class HighScoreManager
{
public:
	std::pair<int, std::string> scores[3][10];
	
private:
	HighScoreManager();
	~HighScoreManager();

	HighScoreManager Instance();
	HighScoreManager(HighScoreManager&);
	void operator=(const HighScoreManager&);

public:
	HighScoreManager* GetInstance();
	void LoadScores(std::string path);
	void SaveScores(std::string path);
	void AddScores(int value, std::string name);
	std::map<int, std::string> GetScores();
};