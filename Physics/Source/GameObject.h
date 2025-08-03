#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "Vector3.h"

struct GameObject
{
	enum GAMEOBJECT_TYPE
	{
		GO_NONE = 0,
		GO_BALL,
		GO_CUBE,
		GO_ASTEROID, //asteroid
		GO_SHIP, //player ship
		GO_BULLET, //player bullet
		GO_ENEMY,
		GO_ENEMY_BULLET,
		GO_MISSILE,
		GO_POWERUP,
		GO_BLACKHOLE,
		GO_BUBBLE,
		GO_BUDDY,
		GO_CLOAK_POWER,
		GO_BUDDY_POWER,
		GO_BOSS_SHIP,
		GO_WALL,
		GO_PILLAR,
		GO_FLIPPER,
		GO_ACCELERATOR,
		GO_ONE_SIDED_WALL,
		GO_SPINNER,
		GO_FLIPPER_END,
		GO_SPINNER_END,
		GO_SCORE_PILLAR,
		GO_BALLPOWERUP,
		GO_SCOREBALL,
		GO_DROPPER,
		GO_TOTAL,
	};
	GAMEOBJECT_TYPE type;
	Vector3 pos;
	Vector3 vel;
	Vector3 scale;
	Vector3 dir;
	float momentOfIntertia;
	float angularVelocity;
	bool active;
	float mass;
	int hp;
	GameObject* missle_target;
	float shoot_bounce_time;
	bool cross;
	Vector3 normal;
	Vector3 pivot;
	int points;
	GameObject* base;
	GameObject(GAMEOBJECT_TYPE typeValue = GO_BALL);
	~GameObject();
};

#endif