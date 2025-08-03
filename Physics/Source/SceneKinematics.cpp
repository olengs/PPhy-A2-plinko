#include "SceneKinematics.h"
#include "GL\glew.h"
#include "Application.h"
#include <sstream>

SceneKinematics::SceneKinematics()
{
}

SceneKinematics::~SceneKinematics()
{
}

void SceneKinematics::Init()
{
	SceneBase::Init();
	srand(time(NULL));
	//Calculating aspect ratio
	m_worldHeight = 100.f;
	m_worldWidth = m_worldHeight * (float)Application::GetWindowWidth() / Application::GetWindowHeight();

	//Physics code here
	m_speed = 1.f;
	
	m_gravity.Set(0, -9.8f, 0); //init gravity as 9.8ms-2 downwards
	Math::InitRNG();

	m_ghost = new GameObject(GameObject::GO_BALL);
	//Exercise 1: construct 10 GameObject with type GO_BALL and add into m_goList
	for (int i = 0; i < 50; ++i) {
		m_goList.emplace_back(new GameObject(GameObject::GO_BALL));
	}
	
}

void SceneKinematics::Update(double dt)
{
	SceneBase::Update(dt);

	//Calculating aspect ratio
	m_worldHeight = 100.f;
	m_worldWidth = m_worldHeight * (float)Application::GetWindowWidth() / Application::GetWindowHeight();

	//Keyboard Section
	if(Application::IsKeyPressed('1'))
		glEnable(GL_CULL_FACE);
	if(Application::IsKeyPressed('2'))
		glDisable(GL_CULL_FACE);
	if(Application::IsKeyPressed('3'))
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	if(Application::IsKeyPressed('4'))
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	
	if(Application::IsKeyPressed('9'))
	{
		//Exercise 6: adjust simulation speed
		m_speed = Math::Min(10.f, m_speed + 10.f * static_cast<float>(dt));
	}
	if(Application::IsKeyPressed('0'))
	{
		//Exercise 6: adjust simulation speed
		m_speed = Math::Max(0.f, m_speed - 10.f * static_cast<float>(dt));
	}
	if(Application::IsKeyPressed('C'))
	{
		std::cout << "clear";
		//Exercise 9: clear screen
		for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it)
		{
			GameObject* go = (GameObject*)*it;
			go->active = false;
		}
	}
	if(Application::IsKeyPressed(' '))
	{
		//Exercise 9: spawn balls
		float x, y;
		//Exercise 9: spawn obstacles
		int w = Application::GetWindowWidth();
		int h = Application::GetWindowHeight();
		x = rand() % w;
		y = rand() % h;
		for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it) {
			GameObject* go = (GameObject*)*it;
			//Exercise 4: spawn ball
			if (go->active == false) {
				go->active = true;
				go->type = GameObject::GO_CUBE;
				go->pos.Set(x / w * m_worldWidth, (h - y) / h * m_worldHeight, 0);
				break;
			}
		}
	}
	if(Application::IsKeyPressed('V'))
	{
		float x, y;
		//Exercise 9: spawn obstacles
		int w = Application::GetWindowWidth();
		int h = Application::GetWindowHeight();
		x = rand() % w;
		y = rand() % h;
		for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it) {
			GameObject* go = (GameObject*)*it;
			//Exercise 4: spawn ball
			if (go->active == false) {
				go->active = true;
				go->type = GameObject::GO_BALL;
				go->pos.Set(x / w * m_worldWidth, (h - y) / h * m_worldHeight, 0);
				go->vel.Set(20, 20, 0);
				break;
			}
		}
	}

	//Mouse Section
	static bool bLButtonState = false;
	//Exercise 10: ghost code here
	if(!bLButtonState && Application::IsMousePressed(0))
	{
		bLButtonState = true;
		std::cout << "LBUTTON DOWN" << std::endl;

		double x, y;
		Application::GetCursorPos(&x, &y);
		int w = Application::GetWindowWidth();
		int h = Application::GetWindowHeight();

		//Exercise 10: spawn ghost ball
		m_ghost->pos.Set(x / w * m_worldWidth, (h - y) / h * m_worldHeight, 0);
	}
	else if(bLButtonState && !Application::IsMousePressed(0))
	{
		bLButtonState = false;
		std::cout << "LBUTTON UP" << std::endl;
		double x, y;
		Application::GetCursorPos(&x, &y);
		int w = Application::GetWindowWidth();
		int h = Application::GetWindowHeight();
		/*
		for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it) {
			GameObject* go = (GameObject*)*it;
			//Exercise 4: spawn ball
			if (go->active == false){
				go->active = true;
				go->type = GameObject::GO_BALL;
				go->pos.Set(x / w * m_worldWidth, (h - y) / h * m_worldHeight, 0);
				go->vel.Set(20, 20, 0);
				break;
			}
		}
		*/
		//Exercise 10: replace Exercise 4 code and use ghost to determine ball velocity
		for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it) {
			GameObject* go = (GameObject*)*it;
			//Exercise 4: spawn ball
			if (go->active == false) {
				go->active = true;
				go->type = GameObject::GO_BALL;
				go->pos.Set(x / w * m_worldWidth, (h - y) / h * m_worldHeight, 0);
				go->vel = m_ghost->pos - go->pos;
				m_ghost->vel = go->vel;

				m_timeGO = go;
				m_timeEstimated1 = -m_timeGO->vel.y / m_gravity.y;
				//float temp2 = (((-temp->vel.y) + sqrt((temp->vel.y * temp->vel.y) - (2 * m_gravity.y * temp->pos.y))) / m_gravity.y);
				m_timeEstimated2 = (((-go->vel.y) + sqrt((go->vel.y * go->vel.y) + (2 * m_gravity.y * go->pos.y))) / m_gravity.y);
				m_heightEstimated = go->pos.y + (((0) - (go->vel.y) * (go->vel.y)) / (2 * (m_gravity.y)));
				m_distanceEstimated = fabs((go->vel.x * m_timeEstimated2));
				
				break;
			}
		}

		//Exercise 11: kinematics equation
		//v = u + a * t
		//t = (v - u ) / a

		//v * v = u * u + 2 * a * s
		//s = - (u * u) / (2 * a)
						
		//s = u * t + 0.5 * a * t * t
		//(0.5 * a) * t * t + (u) * t + (-s) = 0



	}
	
	static bool bRButtonState = false;
	if(!bRButtonState && Application::IsMousePressed(1))
	{
		bRButtonState = true;
		std::cout << "RBUTTON DOWN" << std::endl;
		//Exercise 7: spawn obstacles using GO_CUBE
		double x, y;
		Application::GetCursorPos(&x, &y);
		int w = Application::GetWindowWidth();
		int h = Application::GetWindowHeight();
		for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it) {
			GameObject* go = (GameObject*)*it;
			if (go->active == false) {
				go->active = true;
				go->type = GameObject::GO_CUBE;
				go->pos.Set(x / w * m_worldWidth, (h - y) / h * m_worldHeight, 0);
				go->vel.Set(20, 20, 0);
				break;
			}
		}
	}
	else if(bRButtonState && !Application::IsMousePressed(1))
	{
		bRButtonState = false;
		std::cout << "RBUTTON UP" << std::endl;
	}

	//Physics Simulation Section
	fps = (float)(1.f / dt);
	//Exercise 11: update kinematics information

	for(std::vector<GameObject *>::iterator it = m_goList.begin(); it != m_goList.end(); ++it)
	{
		GameObject *go = (GameObject *)*it;
		if(go->active)
		{
			go->pos += go->vel * dt * m_speed;
			if (m_lastball == go)
			{
				if (go->vel.y >= 0)
				{
					m_timeTaken1 += dt * m_speed;
					m_heightMax = m_timeGO->pos.y;
				}
				if (m_timeGO->pos.y > 0)
				{
					m_timeTaken2 += dt * m_speed;
					m_distanceMax += m_timeGO->vel.x * dt * m_speed;
				}
				m_timeTaken2 = (go->vel.y - m_startingVelY) / m_gravity.y; //time to bottom window
				m_heightMax = (go->vel.y * m_timeTaken1) + (m_gravity.y * m_timeTaken1 * m_timeTaken1);
				m_distanceMax = ((go->vel.x + m_startingVelX) * m_timeTaken2) / 2;
				m_distanceMax = fabs((go->vel.x * m_timeTaken2) + (m_gravity.x * (m_timeTaken2 * m_timeTaken2)));
			}
			if (go->type == GameObject::GO_BALL)
			{
				//Exercise 2: implement equation 1 & 2
				//Exercise 12: replace Exercise 2 code and use average speed instead
				Vector3 u = go->vel;
				go->vel += m_gravity * dt * m_speed;
				Vector3 v = go->vel;
				go->pos += (u + v) * 0.5f * dt * m_speed;
				//Exercise 8: check collision with GO_CUBE
				for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it) {
					GameObject* go2 = (GameObject*)*it;
					if (go2->active && go->type != go2->type && (go2->pos - go->pos).Length() < 4) {
						
						go->active = false;
						go2->active = false;
						break;
					}
				}
				//Exercise 5: unspawn ball when outside window
				if (go->pos.x < 0 || go->pos.y < 0 || go->pos.x > m_worldWidth || go->pos.y > m_worldHeight)
					go->active = false;
			}
		}
	}
}

void SceneKinematics::RenderGO(GameObject *go)
{
	switch(go->type)
	{
	case GameObject::GO_BALL:
		//Exercise 3: render a sphere with radius 1
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x,go->pos.y,go->pos.z);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_BALL], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_CUBE:
		//Exercise 7: render a cube with length 2
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_CUBE], false);
		modelStack.PopMatrix();
		break;
	}
}

void SceneKinematics::Render()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Projection matrix : Orthographic Projection
	Mtx44 projection;
	projection.SetToOrtho(0, m_worldWidth, 0, m_worldHeight, -10, 10);
	projectionStack.LoadMatrix(projection);
	
	// Camera matrix
	viewStack.LoadIdentity();
	viewStack.LookAt(
						camera.position.x, camera.position.y, camera.position.z,
						camera.target.x, camera.target.y, camera.target.z,
						camera.up.x, camera.up.y, camera.up.z
					);
	// Model matrix : an identity matrix (model will be at the origin)
	modelStack.LoadIdentity();
	
	RenderMesh(meshList[GEO_AXES], false);

	for(std::vector<GameObject *>::iterator it = m_goList.begin(); it != m_goList.end(); ++it)
	{
		GameObject *go = (GameObject *)*it;
		if(go->active)
		{
			RenderGO(go);
		}
	}
	if(m_ghost->active)
	{
		RenderGO(m_ghost);
	}

	//On screen text
	std::ostringstream ss;
	ss.precision(5);
	ss << "FPS: " << fps;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 3, 0, 3);
	
	//Exercise 6: print simulation speed
	ss.str("");
	ss.precision(5);
	ss << "Speed: " << m_speed;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 3, 0, 6);
	//Exercise 10: print m_ghost position and velocity information
	ss.str("");
	ss.precision(5);
	ss << "Ghost vel: " << m_ghost->vel;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 3, 0, 9);
	ss.str("");
	ss.precision(5);
	ss << "Ghost pos: " << m_ghost->pos;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 3, 0, 12);
	//Exercise 11: print kinematics information
	ss.str("");
	ss << "Max Height Time: " << m_timeEstimated1;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 2, 0, 21);

	ss.str("");
	ss << "0 Height Time: " << m_timeEstimated2;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 2, 0, 24);

	ss.str("");
	ss << "Max Height: " << m_heightEstimated;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 2, 0, 27);

	ss.str("");
	ss << "Max Horziontal Dist: " << m_distanceEstimated;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(1, 1, 0), 2, 0, 30);
	ss.str("");
	ss << "Max Height Time: " << m_timeEstimated1;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 2, 0, 21);

	ss.str("");
	ss << "0 Height Time: " << m_timeEstimated2;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 2, 0, 24);

	ss.str("");
	ss << "Max Height: " << m_heightEstimated;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 2, 0, 27);

	ss.str("");
	ss << "Time	taken to max height: " << m_timeTaken1;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(1, 1, 0), 2, 0, 32);

	ss.str("");
	ss << "Time	taken to 0 height: " << m_timeTaken2;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(1, 1, 0), 2, 0, 34);

	ss.str("");
	ss << "Max Height Reached: " << m_heightMax;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(1, 1, 0), 2, 0, 36);

	ss.str("");
	ss << "Max Distance Reached: " << m_distanceMax;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(1, 1, 0), 2, 0, 38);


	RenderTextOnScreen(meshList[GEO_TEXT], "Kinematics", Color(0, 1, 0), 3, 0, 0);
}

void SceneKinematics::Exit()
{
	// Cleanup VBO
	for(int i = 0; i < NUM_GEOMETRY; ++i)
	{
		if(meshList[i])
			delete meshList[i];
	}
	glDeleteProgram(m_programID);
	glDeleteVertexArrays(1, &m_vertexArrayID);
	
	//Cleanup GameObjects
	while(m_goList.size() > 0)
	{
		GameObject *go = m_goList.back();
		delete go;
		m_goList.pop_back();
	}
	if(m_ghost)
	{
		delete m_ghost;
		m_ghost = NULL;
	}
}
