#include "SceneGameOver.h"
#include <sstream>
#include "GL\glew.h"

int SceneGameOver::highscore = 0;
int SceneGameOver::lastScore = 0;
bool SceneGameOver::win = 0;

SceneGameOver::SceneGameOver()
{
	
}

SceneGameOver::~SceneGameOver()
{
}

void SceneGameOver::Init()
{
	SceneBase::Init();
	bouncetime = GetTickCount() * 0.001f;
}

void SceneGameOver::Update(double dt)
{
	if (Application::IsKeyPressed(VK_SPACE) && GetTickCount() * 0.001f - bouncetime > 0.5f) {
		Application::changesceneno(0);
	}
}

void SceneGameOver::Render()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	std::ostringstream ss;
	int size = 8;
	if (win) {
		RenderTextOnScreen(meshList[GEO_TEXT], "YOU WIN!", Color(0, 1, 0), size, 10, 30);
	}
	else {
		RenderTextOnScreen(meshList[GEO_TEXT], "YOU LOSE!", Color(0, 1, 0), size, 10, 30);
	}
	size = 4;
	ss.str("");
	ss << "Your Score: " << lastScore;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), size, 15, 25);


	ss.str("");
	ss << "High Score: " << highscore;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), size, 15, 19);

	size = 2;
	RenderTextOnScreen(meshList[GEO_TEXT], "Press SPACE To exit to main menu", Color(0, 1, 0), size, 3, 4);

}

void SceneGameOver::Exit()
{
	SceneBase::Exit();
}

void SceneGameOver::sendHighScore(int newhighscore)
{
	if (highscore < newhighscore) {
		highscore = newhighscore;
	}
	lastScore = newhighscore;
}

void SceneGameOver::setwinorloss(bool newwin)
{
	win = newwin;
}
