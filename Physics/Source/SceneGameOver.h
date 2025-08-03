#pragma once
#include "SceneBase.h"
#include "Application.h"

class SceneGameOver :public SceneBase
{
private:
	static int highscore;
	static int lastScore;

public:
	SceneGameOver();
	~SceneGameOver();
	static bool win;
	virtual void Init();
	virtual void Update(double dt);
	virtual void Render();
	virtual void Exit();
	static void sendHighScore(int newhighscore);
	static void setwinorloss(bool newwin);
protected:
	float bouncetime;

};

