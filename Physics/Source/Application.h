
#ifndef APPLICATION_H
#define APPLICATION_H

#include "timer.h"

typedef int SceneID;
#define SCENESTART 0;
#define SCENEASTEROID 1;
#define SCENEHIGHSCORE 2;
#define SCENEGAMEOVER 3;

class Application
{
public:
	static Application& GetInstance()
	{
		static Application app;
		return app;
	}
	void Init();
	void Run();
	void Exit();
	static SceneID sceneno;
	static bool IsKeyPressed(unsigned short key);
	static bool IsMousePressed(unsigned short key);
	static void GetCursorPos(double *xpos, double *ypos);
	static int GetWindowWidth();
	static int GetWindowHeight();
	static void changesceneno(int newsceneno);
	static bool run;

private:
	Application();
	~Application();
	SceneID lastscene;
	//Declare a window object
	StopWatch m_timer;
};

#endif