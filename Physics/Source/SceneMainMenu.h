#pragma once
#include "Scene.h"
#include "SceneBase.h"
#include "Application.h"

class SceneMainMenu : public SceneBase
{
public:
	SceneMainMenu();
	~SceneMainMenu();

	virtual void Init();
	virtual void Update(double dt);
	virtual void Render();
	virtual void Exit();
protected:
	int choiceID;
	float keypressbouncetime;
};

