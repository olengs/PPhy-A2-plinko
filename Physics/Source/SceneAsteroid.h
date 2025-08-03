#ifndef SCENE_ASTEROID_H
#define SCENE_ASTEROID_H

#include "GameObject.h"
#include <vector>
#include "SceneBase.h"
#include "SceneGameOver.h"

static const float BULLET_SPAWN_RATE = 0.05f;
static const float MISSILE_SPAWN_RATE = 2.f;
static const float ENEMY_BULLET_SPAWN_RATE = 1.0f;
static const float BIG_G = 0.05f;
static const float BLACK_HOLE_SPAWN = 20.f;
static const float BLACK_HOLE_DURATION = 5.f;
static const float BUBBLE_SPAWN = 4.f;
static const float ASTEROID_SPAWN = 1.f;
static const float ENEMY_SPAWN = 4.f;
static const float BUDDY_SPEED = 20.f;
static const float CLOAK_SPAWN_RATE = 10.f;
static const float BUDDY_SPAWN_RATE = 5.f;
static const float CLOAK_ACTIVE = 4.f;
static const float BOSS_BULLET_SPAWN_RATE = 0.2f;
static const float BUBBLE_ACTIVE_TIME = 2.f;

class SceneAsteroid : public SceneBase
{

	static const int MAX_SPEED = 50;
	static const int BULLET_SPEED = 50;
	static const int MISSILE_SPEED = 100;
	static const int MISSILE_POWER = 1;
	static const int MAX_ASTEROID_SIZE = 4;
	static const int LEVEL_1_MAX_ENEMY = 30;

public:
	SceneAsteroid();
	~SceneAsteroid();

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
	void enginesInit();
	void reset();

protected:
	//Physics
	std::vector<GameObject *> m_goList;
	float m_speed;
	float m_worldWidth;
	float m_worldHeight;
	GameObject *m_ship;
	GameObject* boss;
	Vector3 m_force;
	int m_objectCount;
	int m_lives;
	int m_score;
	float m_ship_rotate;
	float m_bullet_bounce_time;
	float m_enemy_bullet_bounce_time;
	float m_missile_bounce_time;
	float black_hole_bounce_time;
	float bubble_bounce_time;
	float asteroid_prevspawn;
	float enemy_prevspawn;
	int level1_clear;
	int level;
	float cloak_bounce_time, buddy_bounce_time;
	bool cloak;
	bool buddy;
	float cloak_active_time;

	float boss_bullet_spawn;
	Vector3 boss_torque;
	Vector3 boss_engine;
	bool boss_turning_direction;

	bool repulsor;

	Vector3 m_torque;
	Vector3 engines[4];
	Vector3 buddy_displacements[4];
	GameObject* buddy_ships[4];
	bool buddy_spot_active[4];
	int buddy_types[4];
	int enemy_on_field;
	int killed_enemies;
};

#endif