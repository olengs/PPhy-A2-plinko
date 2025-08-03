#ifndef SCENE_COLLISION_H
#define SCENE_COLLISION_H

#include "GameObject.h"
#include <vector>
#include "SceneBase.h"
#include "SceneGameOver.h"

class SceneCollision : public SceneBase
{
	const float PowerupInterval = 3.f;
public:
	SceneCollision();
	~SceneCollision();

	virtual void Init();
	virtual void Update(double dt);
	virtual void Render();
	virtual void Exit();

	void RenderGO(GameObject *go);

	GameObject* FetchGO();
	template<size_t N>
	GameObject* GetNearestGO(GameObject* go, GameObject::GAMEOBJECT_TYPE(&foo)[N]);
	template<size_t N>
	int getObjectCount(GameObject::GAMEOBJECT_TYPE(&foo)[N]);
	void ReturnGO(GameObject* go);
	bool isColliding(GameObject* go, GameObject* go2, float dt);
	void CollisionResponse(GameObject* go, GameObject* go2, float dt);
	void SpawnWall(Vector3 pos, Vector3 scale, float rotateAngle);
	void SpawnThickWall(Vector3 pos, Vector3 scale, float rotateAngle);
	void SpawnPillar(Vector3 pos, Vector3 scale);
	void SpawnAccelerator(Vector3 pos, Vector3 scale, float angle);
	void SpawnFlipper(Vector3 pos, Vector3 scale,Vector3 pivot, float angVel);
	void SpawnOneSidedWall(Vector3 pos, Vector3 scale, float angle);
	void SpawnCurveWall(Vector3 pos, Vector3 scale, float angle, float lenFrompivot);
	void SpawnSpinner(Vector3 pos, Vector3 scale, float angularVel);
	void SpawnScorePillar(Vector3 pos, Vector3 scale,int points);
	void SpawnBallPower(Vector3 pos, Vector3 scale);
	void SpawnScoreBall(Vector3 pos, Vector3 Scale, int Score);
	void SpawnBalls();
	void Spawntwowayspinner(Vector3 pos, Vector3 scale, float angularVel);
protected:
	//Physics
	std::vector<GameObject *> m_goList;
	float m_speed;
	float m_worldWidth;
	float m_worldHeight;
	GameObject* dropper;
	int m_objectCount;
	GameObject* m_ghost;
	Vector3 initialP;
	Vector3 finalP;
	GameObject* flipper;
	Vector3 Torque;
	bool flipperPressed;
	GameObject* rayghost;
	int points;
	float ballSpawnBTime;
	float gravity;
	float dropperBTime;
	float PowerBTime;
};

#endif