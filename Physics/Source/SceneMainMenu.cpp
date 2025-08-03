#include "SceneMainMenu.h"
#include <sstream>
#include "GL\glew.h"

SceneMainMenu::SceneMainMenu()
{
}

SceneMainMenu::~SceneMainMenu()
{
}

void SceneMainMenu::Init()
{
	SceneBase::Init();
	choiceID = 0;
	keypressbouncetime = 0;
}

void SceneMainMenu::Update(double dt)
{
	if (Application::IsKeyPressed(VK_DOWN) && choiceID < 2 && GetTickCount() * 0.001 - keypressbouncetime > 0.2f) {
		++choiceID;
		keypressbouncetime = GetTickCount() * 0.001;
	}
	if (Application::IsKeyPressed(VK_UP) && choiceID > 0 && GetTickCount() * 0.001 - keypressbouncetime > 0.2f) {
		--choiceID;
		keypressbouncetime = GetTickCount() * 0.001;
	}
	if (Application::IsKeyPressed(VK_RETURN)) {
		switch (choiceID) {
		case 0:
			Application::changesceneno(1);
			break;
		case 1:
			Application::changesceneno(2);
			break;
		case 2:
			Application::run = 0;
			break;
		default:
			throw("main menu choice not found");
		}
	}
}

void SceneMainMenu::Render()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	//// Projection matrix : Orthographic Projection
	//Mtx44 projection;
	//projection.SetToOrtho(0, m_worldWidth, 0, m_worldHeight, -10, 10);
	//projectionStack.LoadMatrix(projection);

	//// Camera matrix
	//viewStack.LoadIdentity();
	//viewStack.LookAt(
	//	camera.position.x, camera.position.y, camera.position.z,
	//	camera.target.x, camera.target.y, camera.target.z,
	//	camera.up.x, camera.up.y, camera.up.z
	//);
	//// Model matrix : an identity matrix (model will be at the origin)
	//modelStack.LoadIdentity();

	std::ostringstream ss;
	int size = 6;
	
	ss.str("");
	ss << "PINCHINKO";
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), size, 20, 50);
	size = 4;

	if (choiceID == 0) {
		size += 2;
	}
	ss.str("");
	ss << "Start";
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), size, 25, 35);
	size = 4;

	if (choiceID == 1) {
		size += 2;
	}
	ss.str("");
	ss << "HighScore";
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), size, 25,28);
	size = 4;

	if (choiceID == 2) {
		size += 2;
	}
	ss.str("");
	ss << "Quit";
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), size, 25, 21);
	size = 4;
}

void SceneMainMenu::Exit()
{
	SceneBase::Exit();
}
