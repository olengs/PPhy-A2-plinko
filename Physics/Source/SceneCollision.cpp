#include "SceneCollision.h"
#include "GL\glew.h"
#include "Application.h"
#include <sstream>
#include "GameObject.h"

SceneCollision::SceneCollision()
{
}

SceneCollision::~SceneCollision()
{
}

void SceneCollision::Init()
{
	SceneBase::Init();
	//Calculating aspect ratio
	m_worldHeight = 100.f;
	m_worldWidth = m_worldHeight * (float)Application::GetWindowWidth() / Application::GetWindowHeight();
	m_objectCount = 0;

	//Physics code here
	m_speed = 1.f;
	m_ghost = new GameObject(GameObject::GO_BALL);
	gravity = 13.8f;
	points = 0;
	ballSpawnBTime = 0;
	dropperBTime = 0;
	Math::InitRNG();

	//Exercise 2a: Construct 100 GameObject with type GO_ASTEROID and add into m_goList
	for (int i = 0; i < 100; ++i) {
		m_goList.emplace_back(new GameObject(GameObject::GO_ASTEROID));
	}

	//octa --------------------middle , top , top-left , left , bottom-left , bottom, bottom-right, right, top-right
	float scaley = 40;
	Vector3 middle = Vector3(m_worldWidth / 2, m_worldHeight / 2, 0);
	Vector3 normals = Vector3(0, 1, 0);

	GameObject* go = FetchGO();
	go->type = GameObject::GO_DROPPER;
	go->active = true;
	go->pos = Vector3(30, m_worldHeight - 10,0);
	go->scale = Vector3(3, 3, 1);
	go->vel.Set(15, 0, 0);
	dropper = go;

	//for (int i = 0; i < 8; ++i) {
	//	GameObject* go = FetchGO();
	//	float angle = i * Math::DegreeToRadian(45);
	//	go->active = true;
	//	go->type = GameObject::GO_WALL;
	//	go->scale.Set(0.1 * scaley, scaley, 1);
	//	go->pos = Vector3(0, 1 * go->scale.y, 0);
	//	go->pos.Set(go->pos.x * cos(angle) + go->pos.y * sin(angle), go->pos.x * -sin(angle) + go->pos.y * cos(angle));
	//	go->pos += middle;
	//	go->normal.Set(normals.x * cos(angle) + normals.y * sin(angle) ,normals.x * -sin(angle) + normals.y * cos(angle) ,0);
	//}
	//wall with pillar 
	/*
	GameObject* go = FetchGO();
	go->active = true;
	go->type = GameObject::GO_WALL;
	go->scale.Set(0.1 * scaley, scaley, 1);
	go->pos = middle;
	go->normal.Set(0, 1, 0);
	go->normal.Normalize();

	go = FetchGO();
	go->active = true;
	go->type = GameObject::GO_PILLAR;
	go->scale.Set(0.05 * scaley, 0.05 * scaley, 0);
	go->pos = middle + Vector3(-scaley * 0.5, 0, 0);

	go = FetchGO();
	go->active = true;
	go->type = GameObject::GO_PILLAR;
	go->scale.Set(0.05 * scaley, 0.05 * scaley, 0);
	go->pos = middle + Vector3(scaley * 0.5, 0, 0);
	*/
	/*
	//
	//GameObject* go = FetchGO();
	//go->active = true;
	//go->type = GameObject::GO_WALL;
	//go->scale.Set(scaley, scaley, 1);
	//go->pos = middle;
	//go->normal.Set(0, 1, 0);

	//go = FetchGO();
	//go->active = true;
	//go->type = GameObject::GO_WALL;
	//go->scale.Set(scaley, scaley, 1);
	//go->pos = middle;
	//go->normal.Set(1, 0, 0);

	//go = FetchGO();
	//go->active = true;
	//go->type = GameObject::GO_PILLAR;
	//go->scale.Set(0.01f);
	//go->pos = middle + Vector3(scaley * 0.5, scaley * 0.5 ,0);

	//go = FetchGO();
	//go->active = true;
	//go->type = GameObject::GO_PILLAR;
	//go->scale.Set(0.01f);
	//go->pos = middle + Vector3(scaley * 0.5, -scaley * 0.5, 0);

	//go = FetchGO();
	//go->active = true;
	//go->type = GameObject::GO_PILLAR;
	//go->scale.Set(0.01f);
	//go->pos = middle + Vector3(scaley * -0.5, scaley * 0.5, 0);

	//go = FetchGO();
	//go->active = true;
	//go->type = GameObject::GO_PILLAR;
	//go->scale.Set(0.01f);
	//go->pos = middle + Vector3(scaley *- 0.5, scaley *- 0.5, 0);
	//
	//
	*/
	////Vector3 temp;
	////flipper = go;
	////flipperPressed = false;
	////go = FetchGO();
	////go->type = GameObject::GO_PILLAR;
	////go->pos = temp;
	////go->scale.Set(flipper->scale.x / 2);
	////go->vel.Set(0);
	////temp;
	////go = FetchGO();
	////go->type = GameObject::GO_FLIPPER;
	////go->pos = middle + Vector3(18, -40, 0);
	////go->angularVelocity = 0;
	////go->scale.Set(2.f,20,1);
	////go->vel.Set(0);
	////go->normal.Set(0, 1, 0);
	////go->pivot = go->pos + Vector3(go->scale.y / 2, 0, 0);
	////temp = go->pivot;
	////flipper = go;
	////flipperPressed = false;
	//go = FetchGO();
	//go->type = GameObject::GO_PILLAR;
	//go->pos = temp;
	//go->scale.Set(flipper->scale.x / 2);
	//go->vel.Set(0);
	
	//Right Side
	SpawnWall(middle + Vector3(-20, 0, 0), Vector3(2, 100, 1), Math::HALF_PI);
	SpawnWall(middle + Vector3(80, 0, 0), Vector3(2, 100, 1), Math::HALF_PI);
	SpawnWall(middle + Vector3(65, -10, 0), Vector3(2, 80, 1), Math::HALF_PI);
	//SpawnOneSidedWall(middle, Vector3(2, 10, 1), Math::DegreeToRadian(70));
	SpawnFlipper(middle + Vector3(0, -40, 0), Vector3(2.0f, 20, 1), middle + Vector3(0 - 10, -40, 0), 0);
	SpawnFlipper(middle + Vector3(38, -40, 0), Vector3(2.0f, 20, 1), middle + Vector3(38 + 10, -40, 0), 0);
	SpawnCurveWall(middle + Vector3(20,25,0), Vector3(0.5, 5, 1), Math::DegreeToRadian(310), 20);
	SpawnCurveWall(middle + Vector3(60,30,0), Vector3(0.5, 5, 1), Math::DegreeToRadian(270), 20);
	SpawnOneSidedWall(middle + Vector3(65,40,0), Vector3(0.5, 20, 1), Math::DegreeToRadian(-90));
	//SpawnPillar(middle + Vector3(-10,30,0), Vector3(2, 2, 2));
	SpawnAccelerator(middle + Vector3(-5,10,0), Vector3(5, 5, 1),Math::DegreeToRadian(180));
	SpawnAccelerator(middle + Vector3(45,10,0), Vector3(5, 5, 1), 0);
	SpawnSpinner(middle + Vector3(20, 18, 0), Vector3(2, 13, 1), 1);
	SpawnThickWall(middle + Vector3(60, -25, 0), Vector3(5, 15, 1), Math::DegreeToRadian(40));
	SpawnThickWall(middle + Vector3(-13.56, -25, 0), Vector3(5, 15, 1), Math::DegreeToRadian(-40));
	Spawntwowayspinner(middle + Vector3(-5, 30, 0), Vector3(2, 8, 1), 6);
	Spawntwowayspinner(middle + Vector3(45, 30, 0), Vector3(2, 8, 1), 6);
	SpawnScorePillar(middle + Vector3(3, 0, 0), Vector3(2, 2, 1), 200);
	SpawnScorePillar(middle + Vector3(13, -4, 0), Vector3(2, 2, 1), 200);
	SpawnScorePillar(middle + Vector3(23, 0, 0), Vector3(2, 2, 1), 200);
	SpawnScorePillar(middle + Vector3(33, -4, 0), Vector3(2, 2, 1), 200);
	SpawnScorePillar(middle + Vector3(43, 0, 0), Vector3(2, 2, 1), 200);
	SpawnScorePillar(middle + Vector3(20, 35, 0), Vector3(3, 3, 1), 1000);
	//Left side
	SpawnPillar(Vector3(16, middle.y + 20, 0), Vector3(3, 3, 1));//layer 3
	SpawnPillar(Vector3(28, middle.y + 20, 0), Vector3(3, 3, 1));
	SpawnPillar(Vector3(40, middle.y + 20, 0), Vector3(3, 3, 1));
	SpawnPillar(Vector3(52, middle.y + 20, 0), Vector3(3, 3, 1));

	SpawnPillar(Vector3(10, middle.y + 5, 0), Vector3(3, 3, 1));
	SpawnPillar(Vector3(22, middle.y + 5, 0), Vector3(3, 3, 1));
	SpawnPillar(Vector3(34, middle.y + 5, 0), Vector3(3, 3, 1));
	SpawnPillar(Vector3(46, middle.y + 5, 0), Vector3(3, 3, 1));
	SpawnPillar(Vector3(58, middle.y + 5, 0), Vector3(3, 3, 1));

	SpawnPillar(Vector3(16, middle.y - 10, 0), Vector3(3, 3, 1));//layer 3
	SpawnPillar(Vector3(28, middle.y - 10, 0), Vector3(3, 3, 1));
	SpawnPillar(Vector3(40, middle.y - 10, 0), Vector3(3, 3, 1));
	SpawnPillar(Vector3(52, middle.y - 10, 0), Vector3(3, 3, 1));

	SpawnPillar(Vector3(10, middle.y - 25, 0), Vector3(3, 3, 1));
	SpawnPillar(Vector3(22, middle.y - 25, 0), Vector3(3, 3, 1));
	SpawnPillar(Vector3(34, middle.y - 25, 0), Vector3(3, 3, 1));
	SpawnPillar(Vector3(46, middle.y - 25, 0), Vector3(3, 3, 1));
	SpawnPillar(Vector3(58, middle.y - 25, 0), Vector3(3, 3, 1));

	SpawnWall(Vector3(9, 7, 0), Vector3(2, 10, 1), Math::HALF_PI);
	SpawnWall(Vector3(21, 7, 0), Vector3(2, 10, 1), Math::HALF_PI);
	SpawnWall(Vector3(33, 7, 0), Vector3(2, 10, 1), Math::HALF_PI);
	SpawnWall(Vector3(45, 7, 0), Vector3(2, 10, 1), Math::HALF_PI);
	SpawnWall(Vector3(57, 7, 0), Vector3(2, 10, 1), Math::HALF_PI);

	SpawnScoreBall(Vector3(4, 3, 0), Vector3(3, 3, 1), 10);
	SpawnScoreBall(Vector3(16, 3, 0), Vector3(3, 3, 1), 30);
	SpawnScoreBall(Vector3(28, 3, 0), Vector3(3, 3, 1), 20);
	SpawnScoreBall(Vector3(40, 3, 0), Vector3(3, 3, 1), 20);
	SpawnScoreBall(Vector3(52, 3, 0), Vector3(3, 3, 1), 30);
	SpawnScoreBall(Vector3(64, 3, 0), Vector3(3, 3, 1), 10);
}

GameObject* SceneCollision::FetchGO()
{
	//Exercise 3a: Fetch a game object from m_goList and return it
	for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it)
	{
		GameObject* go = (GameObject*)*it;

		if (go->active == false)
		{
			go->active = true;
			return go;
		}
	}
	for (int i = 0; i < 20; ++i)
	{
		GameObject* go = new GameObject(GameObject::GO_ASTEROID);
		m_goList.push_back(go);
	}
	return FetchGO();
}

void SceneCollision::ReturnGO(GameObject* go)
{
	go->active = 0;
	//--m_objectCount;
}

bool SceneCollision::isColliding(GameObject* go, GameObject* go2, float dt)
{
	Vector3 rel, dis;
	float scaleSquared;
	switch (go2->type) {
	case GameObject::GO_FLIPPER_END:
	case GameObject::GO_SPINNER_END:
	case GameObject::GO_PILLAR:
	case GameObject::GO_BALLPOWERUP:
	case GameObject::GO_SCORE_PILLAR:
	case GameObject::GO_SCOREBALL:
	case GameObject::GO_BALL:
	{
		rel = go->vel - go2->vel;
		dis = (go2->pos - go->pos);
		scaleSquared = (go->scale.x + go2->scale.x) * (go->scale.x + go2->scale.x);
		return (dis.LengthSquared() < scaleSquared && rel.Dot(dis) > 0);
	}
	case GameObject::GO_SPINNER:
	{
		Vector3 displacement = go2->pos - go->pos;
		Vector3 N = displacement.Dot(go2->normal) > 0 ? go2->normal : -go2->normal;
		Vector3 NP(go2->normal.y, -go2->normal.x);
		Vector3 dis2 = go2->pivot - go->pos;
		//float r = displacement.Dot(NP);
		float r = dis2.Dot(NP);
		//std::cout << r << std::endl;
		float angularvel = go2->pivot.x > go2->pos.x ? go2->angularVelocity : go2->angularVelocity;
		//float angularvel = displacement.Dot(go2->normal) > 0 ? go2->angularVelocity : -go2->angularVelocity;
		Vector3 relVel = go->vel - N * r * angularvel;
		//return  N.Dot(go->vel) > 0 && N.Dot(relVel) > 0 && displacement.Dot(N) < go->scale.x + go2->scale.x / 2 && abs(displacement.Dot(NP)) < go2->scale.y / 2;
		return  N.Dot(relVel) > 0 && displacement.Dot(N) < go->scale.x + go2->scale.x / 2 && abs(displacement.Dot(NP)) < go2->scale.y / 2;

	}
	case GameObject::GO_FLIPPER:
	{
		//Vector3 dis_from_pivot = go2->pos - go2->pivot;
		//float x1 = go2->pos.x + dis_from_pivot.x;
		//float y1 = go2->pos.y + dis_from_pivot.y;
		//float x2 = go2->pos.x - dis_from_pivot.x;
		//float y2 = go2->pos.y - dis_from_pivot.y;
		//float x3 = go->pos.x;
		//float y3 = go->pos.y;
		//float x4 = go->pos.x - go->vel.x;
		//float y4 = go->pos.x - go->vel.y;
		//float deno = ((x1 - x2) * (y3 - y4)) - ((y1 - y2) * (x3 - x4));
		//if (deno == 0) {
		//	return false;
		//}
		//float t = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / deno;
		//float u = -((x1 - x2) * (y1 - y3) - (y1 - y2) * (x1 - x3)) / deno;
		//if (t >= -1 && t <= 1 && u <= 1.0f) {
		//	Vector3 intersect;
		//	intersect.x = x1 + t * (x2 - x1);
		//	intersect.y = y1 + t * (y2 - y1);
		//	float dist = (go->pos - intersect).Length();
		//	//if(dist < go->scale.x + go2->scale.x / 2)
		//	//rayghost->pos = intersect;
		//	return dist < go->scale.x + go2->scale.x / 2;
		//}
		//else {
		//	return false;
		//}
		//break;
		Vector3 displacement = go2->pos - go->pos;
		Vector3 N = displacement.Dot(go2->normal) > 0 ? go2->normal : -go2->normal;
		Vector3 NP(go2->normal.y, -go2->normal.x);
		Vector3 dis2 = go2->pivot - go->pos;
		//float r = displacement.Dot(NP);
		float r = dis2.Dot(NP);
		//std::cout << r << std::endl;
		float angularvel = go2->pivot.x > go2->pos.x ? -go2->angularVelocity : go2->angularVelocity;
		Vector3 relVel = go->vel - N * r * angularvel;
		//return  N.Dot(go->vel) > 0 && N.Dot(relVel) > 0 && displacement.Dot(N) < go->scale.x + go2->scale.x / 2 && abs(displacement.Dot(NP)) < go2->scale.y / 2;
		return  N.Dot(relVel) > 0 && displacement.Dot(N) < go->scale.x + go2->scale.x / 2 && abs(displacement.Dot(NP)) < go2->scale.y / 2;
	}
	case GameObject::GO_ACCELERATOR:
	case GameObject::GO_WALL:
	{
		Vector3 displacement = go2->pos - go->pos;
		Vector3 N = displacement.Dot(go2->normal) > 0 ? go2->normal : -go2->normal;
		Vector3 NP(go2->normal.y, -go2->normal.x);
		return  N.Dot(go->vel) > 0 && displacement.Dot(N) < go->scale.x + go2->scale.x / 2 && abs(displacement.Dot(NP)) < go2->scale.y / 2;
	}
	case GameObject::GO_ONE_SIDED_WALL:
	{
		Vector3 displacement = go2->pos - go->pos;
		Vector3 NP(go2->normal.y, -go2->normal.x);
		Vector3 N = go2->normal;
		return  N.Dot(go->vel) > 0 && displacement.Dot(N) < go->scale.x + go2->scale.x / 2 && abs(displacement.Dot(NP)) < go2->scale.y / 2;
	}
	}
	return 0;
}

void SceneCollision::CollisionResponse(GameObject* go, GameObject* go2, float dt)
{
	switch (go2->type) {
	case GameObject::GO_SCOREBALL:
		go->active = false;
		points += go2->points;
	case GameObject::GO_SPINNER:
	{
		Vector3 displacement = go2->pivot - go->pos;
		Vector3 N = displacement.Dot(go2->normal) > 0 ? go2->normal : -go2->normal;
		Vector3 NP(go2->normal.y, -go2->normal.x);
		float r = displacement.Dot(NP);
		//Vector3 N = displacement.Dot(go2->normal) > 0 ? go2->normal : -go2->normal;
		float angularvel = go2->pivot.x > go2->pos.x ? go2->angularVelocity : go2->angularVelocity;
		Vector3 relVel = go->vel - go2->normal * r * angularvel;
		if (go->vel.Dot(N) < 0) {
			go->vel = go->vel + N * r * angularvel;
		}
		else {
			go->vel = go->vel - (2 * go->vel.Dot(N) * N) + N * r * angularvel;
		}
		//go->vel = go->vel - (2 * go->vel.Dot(go2->normal) * go2->normal) + go2->normal * r * go2->angularVelocity;
		//go->vel = go->vel - (2 * go->vel.Dot(N) * N) + N * r * go2->angularVelocity;
		//go->vel *= 1.1;
		go->vel *= 0.9;
		break;
	}
	case GameObject::GO_FLIPPER:
	{
		Vector3 displacement = go2->pivot - go->pos;
		Vector3 N = displacement.Dot(go2->normal) > 0 ? go2->normal : -go2->normal;
		Vector3 NP(go2->normal.y, -go2->normal.x);
		float r = displacement.Dot(NP);
		//std::cout << r << std::endl;
		//Vector3 N = displacement.Dot(go2->normal) > 0 ? go2->normal : -go2->normal;
		float angularvel = go2->pivot.x > go2->pos.x ? -go2->angularVelocity : go2->angularVelocity;
		Vector3 relVel = go->vel - go2->normal * r * angularvel;
		if (go->vel.Dot(N) < 0) {
			go->vel =  go->vel + N * r * angularvel;
		}
		else {
			go->vel = go->vel - (2 * go->vel.Dot(N) * N) + N * r * angularvel;
		}
		//go->vel = go->vel - (2 * go->vel.Dot(go2->normal) * go2->normal) + go2->normal * r * go2->angularVelocity;
		//go->vel = go->vel - (2 * go->vel.Dot(N) * N) + N * r * go2->angularVelocity;
		//go->vel *= 1.1;
		go->vel *= 0.9;
		break;
	}
	case GameObject::GO_ONE_SIDED_WALL:
	case GameObject::GO_WALL:
	{
		go->vel = go->vel - (2 * go->vel.Dot(go2->normal) * go2->normal);
		break;
	}
	case GameObject::GO_SCORE_PILLAR:
		points += go2->points;
	case GameObject::GO_FLIPPER_END:
	case GameObject::GO_SPINNER_END:
	case GameObject::GO_PILLAR:
	{
		Vector3 N = go2->pos - go->pos;
		N.Normalize();
		go->vel = go->vel - (2 * go->vel.Dot(N) * N);
		break;
	}
	case GameObject::GO_BALL:
	{
		initialP = go->mass * go->vel + go2->mass * go2->vel;
		//Vector3 v1 = ((2 * go2->mass * go2->vel) + (go->vel * (go->mass - go2->mass))) * (1 / (go->mass + go2->mass));
		Vector3 proj = (go->vel - go2->vel).ProjectOn(go->pos - go2->pos);
		Vector3 v1 = go->vel - (2 * go2->mass) / (go->mass + go2->mass) * proj;
		Vector3 v2 = go2->vel - (2 * go->mass) / (go->mass + go2->mass) * -proj;
		go->vel = v1;
		go2->vel = v2;
		finalP = go->mass * go->vel + go2->mass * go2->vel;
		break;
	}
	case GameObject::GO_ACCELERATOR:
	{
		go->vel += go2->normal * go->vel.Length() * 0.07;
		return;
	}
	case GameObject::GO_BALLPOWERUP:
		go2->active = false;
		SpawnBalls();
		return;
	}
	go->vel *= 0.9;
	return;
}

void SceneCollision::SpawnWall(Vector3 pos, Vector3 scale, float rotateAngle)
{
	GameObject* go = FetchGO();
	go->type = GameObject::GO_WALL;
	go->pos = pos;
	go->scale = scale;
	go->normal.Set(1 * -sin(rotateAngle), 1 * cos(rotateAngle), 0);

	go = FetchGO();
	go->type = GameObject::GO_PILLAR;
	go->pos = Vector3(-scale.y / 2, 0, 0);
	go->pos.Set(go->pos.x * cos(rotateAngle), go->pos.x * sin(rotateAngle), 0);
	go->pos += pos;
	go->scale.Set(scale.x / 2);

	go = FetchGO();
	go->type = GameObject::GO_PILLAR;
	go->pos = Vector3(scale.y / 2, 0, 0);
	go->pos.Set(go->pos.x * cos(rotateAngle), go->pos.x * sin(rotateAngle), 0);
	go->pos += pos;
	go->scale.Set(scale.x / 2);
}

void SceneCollision::SpawnThickWall(Vector3 pos, Vector3 scale, float rotateAngle)
{
	GameObject* go = FetchGO();
	go->type = GameObject::GO_WALL;
	go->pos = pos;
	go->scale = scale;
	go->normal.Set(1 * -sin(rotateAngle), 1 * cos(rotateAngle), 0);

	go = FetchGO();
	go->type = GameObject::GO_WALL;
	go->pos = pos;
	go->scale.Set(scale.y, scale.x, 0);
	go->normal.Set(1 * cos(rotateAngle), 1 * sin(rotateAngle), 0);

	go = FetchGO();
	go->active = true;
	go->type = GameObject::GO_PILLAR;
	go->scale.Set(0.01f);
	go->pos = Vector3(scale.y * 0.5, scale.x * 0.5 ,0);
	go->pos.Set(go->pos.x * cos(rotateAngle) + go->pos.y * -sin(rotateAngle), go->pos.x * sin(rotateAngle) + go->pos.y * cos(rotateAngle));
	go->pos += pos;

	go = FetchGO();
	go->active = true;
	go->type = GameObject::GO_PILLAR;
	go->scale.Set(0.01f);
	go->pos = Vector3(scale.y * 0.5, -scale.x * 0.5, 0);
	go->pos.Set(go->pos.x * cos(rotateAngle) + go->pos.y * -sin(rotateAngle), go->pos.x * sin(rotateAngle) + go->pos.y * cos(rotateAngle));
	go->pos += pos;

	go = FetchGO();
	go->active = true;
	go->type = GameObject::GO_PILLAR;
	go->scale.Set(0.01f);
	go->pos = Vector3(scale.y * -0.5, scale.x * 0.5, 0);
	go->pos.Set(go->pos.x * cos(rotateAngle) + go->pos.y * -sin(rotateAngle), go->pos.x * sin(rotateAngle) + go->pos.y * cos(rotateAngle));
	go->pos += pos;

	go = FetchGO();
	go->active = true;
	go->type = GameObject::GO_PILLAR;
	go->scale.Set(0.01f);
	go->pos = Vector3(scale.y *- 0.5, scale.x *- 0.5, 0);
	go->pos.Set(go->pos.x * cos(rotateAngle) + go->pos.y * -sin(rotateAngle), go->pos.x * sin(rotateAngle) + go->pos.y * cos(rotateAngle));
	go->pos += pos;

}

void SceneCollision::SpawnPillar(Vector3 pos, Vector3 scale)
{
	GameObject* go = FetchGO();
	go->pos = pos;
	go->scale = scale;
	go->type = GameObject::GO_PILLAR;

}

void SceneCollision::SpawnAccelerator(Vector3 pos, Vector3 scale, float angle)
{
	GameObject* go = FetchGO();
	go->type = GameObject::GO_ACCELERATOR;
	go->pos = pos;
	go->scale = scale;
	go->normal.Set(0, 1, 0);
	go->normal.Set(go->normal.x * cos(angle) + go->normal.y * -sin(angle), go->normal.x * sin(angle) + go->normal.y * cos(angle));
}

void SceneCollision::SpawnFlipper(Vector3 pos, Vector3 scale,Vector3 pivot, float angVel)
{
	GameObject* temp;
	GameObject* go = FetchGO();
	go->type = GameObject::GO_FLIPPER;
	//go->pos = middle + Vector3(-18, -40, 0);
	go->pos = pos;
	go->angularVelocity = 0;
	//go->scale.Set(2.0f, 20, 1);
	go->scale = scale;
	go->vel.SetZero();
	go->normal.Set(0, 1, 0);
	go->pivot = pivot;
	flipper = go;
	temp = go;

	go = FetchGO();
	go->type = GameObject::GO_PILLAR;
	go->pos = pivot;
	go->scale.Set(scale.x / 2);
	go->vel.Set(0);

	go = FetchGO();
	go->type = GameObject::GO_FLIPPER_END;
	Vector3 Displacement = pos - pivot;
	go->pos = pos + Displacement;
	go->scale.Set(scale.x / 2);
	go->vel.SetZero();
	go->normal.Set(0, 1, 0);
	go->base = go;
	go->pivot = pivot;
}

void SceneCollision::SpawnOneSidedWall(Vector3 pos, Vector3 scale, float angle)
{
	GameObject* go = FetchGO();
	go->type = GameObject::GO_ONE_SIDED_WALL;
	go->pos = pos;
	go->scale = scale;
	go->normal = Vector3(0,1,0);
	go->normal.Set(go->normal.y * -sin(angle), go->normal.y * cos(angle), 0);
}

void SceneCollision::SpawnCurveWall(Vector3 pos, Vector3 scale, float angle, float len)
{
	float theta = 0;
	for (int i = -5; i < 5; ++i) {
		GameObject* go = FetchGO();
		go->type = GameObject::GO_WALL;
		theta += Math::DegreeToRadian(9);
		go->pos = Vector3(0, len, 0);
		go->pos.Set(go->pos.y * -sin(angle + theta), go->pos.y * cos(angle + theta));
		go->pos += pos;
		go->normal.Set(0 , 1, 0);
		go->normal.Set(go->normal.y * -sin(angle + theta), go->normal.y * cos(angle + theta));
		go->scale = scale;
	}
}

void SceneCollision::SpawnSpinner(Vector3 pos, Vector3 scale, float angularVel)
{
	GameObject* temp;
	GameObject* go = FetchGO();
	go->type = GameObject::GO_PILLAR;
	go->pos = pos;
	go->scale.Set(scale.x);
	
	go = FetchGO();
	go->type = GameObject::GO_SPINNER;
	go->pos.Set(scale.y / 2, 0, 0);
	go->pos += pos;
	go->pivot = pos;
	go->normal.Set(0, 1, 0);
	go->angularVelocity = angularVel;
	go->scale = scale;
	temp = go;

	go = FetchGO();
	go->type = GameObject::GO_SPINNER_END;
	go->pos.Set(scale.y, 0, 0);;
	go->pos += pos;
	go->scale.Set(scale.x / 2);
	go->vel.SetZero();
	go->normal = temp->normal;
	go->base = temp;
	go->pivot = pos;

	go = FetchGO();
	go->type = GameObject::GO_SPINNER;
	go->pos.Set(-scale.y / 2, 0, 0);
	go->pos += pos;
	go->pivot = pos;
	go->normal.Set(0, -1, 0);	
	go->angularVelocity = angularVel;
	go->scale = scale;
	temp = go;

	go = FetchGO();
	go->type = GameObject::GO_SPINNER_END;
	go->pos.Set(-scale.y, 0, 0);;
	go->pos += pos;
	go->scale.Set(scale.x / 2);
	go->vel.SetZero();
	go->normal = temp->normal;
	go->base = temp;
	go->pivot = pos;

	go = FetchGO();
	go->type = GameObject::GO_SPINNER;
	go->pos.Set(0, scale.y / 2, 0);
	go->pos += pos;
	go->pivot = pos;
	go->normal.Set(-1, 0, 0);		
	go->angularVelocity = angularVel;
	go->scale = scale;
	temp = go;

	go = FetchGO();
	go->type = GameObject::GO_SPINNER_END;
	go->pos.Set(0, scale.y, 0);;
	go->pos += pos;
	go->scale.Set(scale.x / 2);
	go->vel.SetZero();
	go->normal = temp->normal;
	go->base = temp;
	go->pivot = pos;

	go = FetchGO();
	go->type = GameObject::GO_SPINNER;
	go->pos.Set(0,-scale.y / 2, 0);
	go->pos += pos;
	go->pivot = pos;
	go->normal.Set(1,0, 0);	
	go->angularVelocity = angularVel;
	go->scale = scale;
	temp = go;

	go = FetchGO();
	go->type = GameObject::GO_SPINNER_END;
	go->pos.Set(0, -scale.y, 0);;
	go->pos += pos;
	go->scale.Set(scale.x / 2);
	go->vel.SetZero();
	go->normal = temp->normal;
	go->base = temp;
	go->pivot = pos;

}

void SceneCollision::SpawnScorePillar(Vector3 pos, Vector3 scale, int points)
{
	GameObject* go = FetchGO();
	go->pos = pos;
	go->scale = scale;
	go->type = GameObject::GO_SCORE_PILLAR;
	go->points = points;
}

void SceneCollision::SpawnBallPower(Vector3 pos, Vector3 scale)
{
	GameObject* go = FetchGO();
	go->pos = pos;
	go->scale = scale;
	go->type = GameObject::GO_BALLPOWERUP;
}

void SceneCollision::SpawnScoreBall(Vector3 pos, Vector3 Scale, int Score)
{
	GameObject* go = FetchGO();
	go->pos = pos;
	go->scale = Scale;
	go->type = GameObject::GO_SCOREBALL;
	go->points = Score;
}

void SceneCollision::SpawnBalls()
{
	m_objectCount += 5;
}

void SceneCollision::Spawntwowayspinner(Vector3 pos, Vector3 scale, float angularVel)
{
	GameObject* temp;
	GameObject* go = FetchGO();
	go->type = GameObject::GO_PILLAR;
	go->pos = pos;
	go->scale.Set(scale.x/2);

	go = FetchGO();
	go->type = GameObject::GO_SPINNER;
	go->pos.Set(scale.y / 2, 0, 0);
	go->pos += pos;
	go->pivot = pos;
	go->normal.Set(0, 1, 0);
	go->angularVelocity = angularVel;
	go->scale = scale;
	temp = go;

	go = FetchGO();
	go->type = GameObject::GO_SPINNER_END;
	go->pos.Set(scale.y, 0, 0);;
	go->pos += pos;
	go->scale.Set(scale.x / 2);
	go->vel.SetZero();
	go->normal = temp->normal;
	go->base = temp;
	go->pivot = pos;

	go = FetchGO();
	go->type = GameObject::GO_SPINNER;
	go->pos.Set(-scale.y / 2, 0, 0);
	go->pos += pos;
	go->pivot = pos;
	go->normal.Set(0, -1, 0);
	go->angularVelocity = angularVel;
	go->scale = scale;
	temp = go;

	go = FetchGO();
	go->type = GameObject::GO_SPINNER_END;
	go->pos.Set(-scale.y, 0, 0);;
	go->pos += pos;
	go->scale.Set(scale.x / 2);
	go->vel.SetZero();
	go->normal = temp->normal;
	go->base = temp;
	go->pivot = pos;
}

template<size_t N>
int SceneCollision::getObjectCount(GameObject::GAMEOBJECT_TYPE(&foo)[N])
{
	int Count = 0;
	for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it) {
		for (int i = 0; i < N; ++i) {
			if (go2->type == foo[i]) {
				++Count;
				break;
			}
		}
	}
	return Count;
}

void SceneCollision::Update(double dt)
{
	SceneBase::Update(dt);
	Torque.SetZero();
	//Calculating aspect ratio
	m_worldHeight = 100.f;
	m_worldWidth = m_worldHeight * (float)Application::GetWindowWidth() / Application::GetWindowHeight();
	
	if(Application::IsKeyPressed('9'))
	{
		m_speed = Math::Max(0.f, m_speed - 0.1f);
	}
	if(Application::IsKeyPressed('0'))
	{
		m_speed += 0.1f;
	}

	//Exercise 6: set m_force values based on WASD
	static bool bLButtonState = false;
	//Exercise 10: ghost code here
	if (!bLButtonState && Application::IsMousePressed(0))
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
	else if (bLButtonState && Application::IsMousePressed(0)) {
		//bLButtonState = true;
		std::cout << "LBUTTON HOLD" << std::endl;

		double x, y;
		Application::GetCursorPos(&x, &y);
		int w = Application::GetWindowWidth();
		int h = Application::GetWindowHeight();

		Vector3 MousePos;
		//Exercise 10: spawn ghost ball
		m_ghost->active = true;
		m_ghost->vel = m_ghost->pos - Vector3((x / w * m_worldWidth, (h - y) / h * m_worldHeight, 0));
		m_ghost->scale.Set(Math::Clamp(m_ghost->vel.Length(), 2.f, 10.f));
	}
	else if (bLButtonState && !Application::IsMousePressed(0))
	{
		bLButtonState = false;
		std::cout << "LBUTTON UP" << std::endl;
		double x, y;
		Application::GetCursorPos(&x, &y);
		int w = Application::GetWindowWidth();
		int h = Application::GetWindowHeight();

		for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it) {
			GameObject* go = (GameObject*)*it;
			//Exercise 4: spawn ball
			if (go->active == false) {
				go->active = true;
				go->type = GameObject::GO_BALL;
				go->pos = m_ghost->pos;
				go->vel = m_ghost->vel;
				go->scale = m_ghost->scale;
				//go->scale.Set(2);
				go->mass = go->scale.x * go->scale.y * go->scale.z;
				m_ghost->active = false;
				break;
			}
		}
	}
	static bool bRButtonState = false;
	if (!bRButtonState && Application::IsMousePressed(1))
	{
		bRButtonState = true;
		std::cout << "RBUTTON DOWN" << std::endl;
		
		double x, y;
		Application::GetCursorPos(&x, &y);
		int w = Application::GetWindowWidth();
		int h = Application::GetWindowHeight();

		//Exercise 10: spawn ghost ball
		m_ghost->pos.Set(x / w * m_worldWidth, (h - y) / h * m_worldHeight, 0);

	}
	else if (bRButtonState && !Application::IsMousePressed(1))
	{
		bRButtonState = false;
		std::cout << "RBUTTON UP" << std::endl;
		double x, y;
		Application::GetCursorPos(&x, &y);
		int w = Application::GetWindowWidth();
		int h = Application::GetWindowHeight();
		for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it) {
			GameObject* go = (GameObject*)*it;
			if (go->active == false) {
				go->active = true;
				go->type = GameObject::GO_BALL;
				go->pos.Set(x / w * m_worldWidth, (h - y) / h * m_worldHeight, 0);
				go->vel = m_ghost->pos - go->pos;
				m_ghost->vel = go->vel;
				go->scale.Set(2);
				go->mass = 8;
				break;
			}
		}
	}
	if (Application::IsKeyPressed('R')) {
		for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it) {
			GameObject* go = (GameObject*)*it;
			if (go->active) {
				if(go->type == GameObject::GO_BALL)
				go->active = false;
			}
		}
	}
	if (Application::IsKeyPressed('T') && GetTickCount() * 0.001f - ballSpawnBTime > 0.5f) {
		ballSpawnBTime = GetTickCount() *  0.001f;
		GameObject* go = FetchGO();
		go->type = GameObject::GO_BALL;
		go->pos = Vector3(m_worldWidth - 15, 10, 0);
		go->vel = Vector3(0, Math::RandFloatMinMax(60.f,70.f), 0);
		go->scale = Vector3(2,2,2);
		go->mass = 8;
	}
	if (Application::IsKeyPressed('G') && GetTickCount() * 0.001f - dropperBTime > 0.5f && m_objectCount > 0) {
		--m_objectCount;
		dropperBTime = GetTickCount() * 0.001f;
		GameObject* go = FetchGO();
		go->type = GameObject::GO_BALL;
		go->pos = dropper->pos;
		go->vel = Vector3(0, 0, 0);
		go->scale = Vector3(2, 2, 2);
		go->mass = 8;
	}
	if (GetTickCount() * 0.001f - PowerBTime > PowerupInterval) {
		PowerBTime = GetTickCount() * 0.001f;
		SpawnBallPower(Vector3(Math::RandFloatMinMax(83, 135), Math::RandFloatMinMax(20, 40), 0), Vector3(2, 2, 2));
	}
	if (Application::IsKeyPressed('F') && !flipperPressed) {
		flipperPressed = true;
		Torque = Vector3(0, -0.2f , 0).Cross(Vector3(flipper->scale.y / 2, 0, 0));
	}
	for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it) {
		GameObject* go = (GameObject*)*it;
		if (go->active) {
			float angle = 0;
			if (go->pos.y <= go->scale.y && go->vel.y < 0) {
				go->active = false;
				continue;
			}
			if (go->pos.x <= go->scale.x && go->vel.x < 0 || go->pos.x > m_worldWidth - go->scale.x && go->vel.x > 0) {
				//note sin and cos takes in radians
				go->vel.x *= -1;
			}
			if (go->pos.y <= go->scale.y && go->vel.y < 0 || go->pos.y > m_worldHeight - go->scale.y && go->vel.y > 0) {
				//note sin and cos takes in radians
				go->vel.y *= -1;
			}
			if (go->pos.x < go->scale.x && go->vel.x < 0 || go->pos.x > m_worldWidth - go->scale.x && go->vel.x > 0) {
				ReturnGO(go);
			}
			if (go->type == GameObject::GO_BALL) {
				go->vel.y -= gravity * dt;
				go->vel -= 0.1 * go->vel * dt;
				//go->vel -= 0.3 * 

				Vector3 dir = go->vel.Normalized();
				go->vel = Math::Clamp(go->vel.Length(), -100.f, 100.f) * dir;
				go->pos += go->vel * dt * m_speed;
			}
			if (go->type == GameObject::GO_SPINNER) {
				Vector3 Displacement = go->pos - go->pivot;
				float angle = Math::DegreeToRadian(go->angularVelocity);
				Displacement.Set(Displacement.x* cos(angle) + Displacement.y * -sin(angle), Displacement.x* sin(angle) + Displacement.y * cos(angle));
				go->normal.Set(go->normal.x* cos(angle) + go->normal.y * -sin(angle), go->normal.x* sin(angle) + go->normal.y * cos(angle));
				go->pos = go->pivot + Displacement;
			}
			if (go->type == GameObject::GO_DROPPER) {
				go->pos += go->vel * dt * m_speed;
				if (go->pos.x > 62 || go->pos.x < 2) {
					go->vel.x *= -1;
				}
			}
			if (go->type == GameObject::GO_FLIPPER) {
				Vector3 Displacement = go->pos - go->pivot;
				go->angularVelocity -= 1 * dt;
				Vector3 NP(go->normal.y,-go->normal.x);
				NP = go->pivot.x > go->pos.x ? Vector3(NP.x, -NP.y, 0) : NP;
				if (asinf(NP.y / NP.Length()) > Math::DegreeToRadian(50)) {
					go->angularVelocity = -4;
				}
				if (asinf(NP.y / NP.Length()) < Math::DegreeToRadian(-20)) {
					go->angularVelocity = 0;
					flipperPressed = false;
				}
				go->angularVelocity += Torque.z;
				float angle = Math::DegreeToRadian(go->angularVelocity);
				angle = go->pivot.x > go->pos.x ? -angle : angle;
				Displacement.Set(Displacement.x * cos(angle) + Displacement.y * -sin(angle), Displacement.x * sin(angle) + Displacement.y * cos(angle));
				go->normal.Set(go->normal.x * cos(angle) + go->normal.y * -sin(angle), go->normal.x * sin(angle) + go->normal.y * cos(angle));
				go->pos = go->pivot + Displacement;
			}
			if (go->type == GameObject::GO_FLIPPER_END) {
				Vector3 Displacement = go->pos - go->pivot;
				go->angularVelocity -= 1 * dt;
				Vector3 NP(go->normal.y, -go->normal.x);
				NP = go->pivot.x > go->pos.x ? Vector3(NP.x, -NP.y, 0) : NP;
				if (asinf(NP.y / NP.Length()) > Math::DegreeToRadian(50)) {
					go->angularVelocity = -4;
				}
				if (asinf(NP.y / NP.Length()) < Math::DegreeToRadian(-20)) {
					go->angularVelocity = 0;
					flipperPressed = false;
				}
				go->angularVelocity += Torque.z;
				float angle = Math::DegreeToRadian(go->angularVelocity);
				angle = go->pivot.x > go->pos.x ? -angle : angle;
				Displacement.Set(Displacement.x * cos(angle) + Displacement.y * -sin(angle), Displacement.x * sin(angle) + Displacement.y * cos(angle));
				go->normal.Set(go->normal.x * cos(angle) + go->normal.y * -sin(angle), go->normal.x * sin(angle) + go->normal.y * cos(angle));
				go->pos = go->pivot + Displacement;
			}
			if (go->type == GameObject::GO_SPINNER_END) {
				Vector3 Displacement = go->pos - go->pivot;
				float angle = Math::DegreeToRadian(go->base->angularVelocity);
				Displacement.Set(Displacement.x* cos(angle) + Displacement.y * -sin(angle), Displacement.x* sin(angle) + Displacement.y * cos(angle));
				go->normal.Set(go->normal.x* cos(angle) + go->normal.y * -sin(angle), go->normal.x* sin(angle) + go->normal.y * cos(angle));
				go->pos = go->pivot + Displacement;
			}
			for (std::vector<GameObject*>::iterator it2 = it + 1; it2 != m_goList.end(); ++it2) {
				GameObject* go2 = (GameObject*)*it2;
				if (go2->active) {
					if (go->type != GameObject::GO_BALL) {
						if (go2->type != GameObject::GO_BALL) {
							continue;
						}
						else {
							if (isColliding(go2, go, dt)) {
								CollisionResponse(go2, go, dt);
								break;
							}
						}
					}
					else {
						if (isColliding(go, go2, dt)) {
							CollisionResponse(go, go2, dt);
							break;
						}
					}
				}
			}
		}
	}
}

void SceneCollision::RenderGO(GameObject *go)
{

	switch(go->type)
	{
	case GameObject::GO_BALL:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_BALL], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_DROPPER:
	case GameObject::GO_ONE_SIDED_WALL:
	case GameObject::GO_WALL:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Rotate(Math::RadianToDegree(atan2(go->normal.y, go->normal.x)), 0, 0, 1);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_WALL], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_FLIPPER_END:
	case GameObject::GO_SPINNER_END:
	case GameObject::GO_PILLAR:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_PILLAR], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_SCORE_PILLAR:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_GREEN_BALL], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_BALLPOWERUP:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_BALL_POWERUP], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_SPINNER:
	case GameObject::GO_FLIPPER:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Rotate(Math::RadianToDegree(atan2(go->normal.y, go->normal.x)), 0, 0, 1);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_FLIPPER], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_ACCELERATOR:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Rotate(Math::RadianToDegree(atan2(go->normal.y, go->normal.x)), 0, 0, 1);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_ACCELERATOR], false);
		modelStack.PopMatrix();
		break;
	}
}

void SceneCollision::Render()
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
	
	if (m_ghost->active) {
		RenderGO(m_ghost);
	}
	RenderMesh(meshList[GEO_AXES], false);
	for(std::vector<GameObject *>::iterator it = m_goList.begin(); it != m_goList.end(); ++it)
	{
		GameObject *go = (GameObject *)*it;
		if(go->active)
		{
			RenderGO(go);
		}
	}

	std::ostringstream ss;
	ss.str("");
	ss.precision(5);
	ss << "Score:" << points;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 3, 50,3);
	//On screen text
	ss.str("");
	ss.precision(5);
	ss << "Balls:" << m_objectCount;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 3, 2, 55);
	
	ss.str("");
	ss.precision(5);
	ss << "FPS:" << fps;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 3, 2, 58);	

	ss.str("");
	ss.precision(5);
	ss << "10";
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 2, 0, 3);

	ss.str("30");
	ss.precision(5);
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 2, 5, 3);

	ss.str("20");
	ss.precision(5);
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 2, 11, 3);

	ss.str("20");
	ss.precision(5);
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 2, 16, 3);

	ss.str("30");
	ss.precision(5);
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 2, 21.5, 3);

	ss.str("10");
	ss.precision(5);
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 2, 27, 3);
}

void SceneCollision::Exit()
{
	SceneBase::Exit();
	//Cleanup GameObjects
	while(m_goList.size() > 0)
	{
		GameObject *go = m_goList.back();
		delete go;
		m_goList.pop_back();
	}
}
