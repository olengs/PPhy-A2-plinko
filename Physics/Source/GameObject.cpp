#include "GameObject.h"

GameObject::GameObject(GAMEOBJECT_TYPE typeValue)
	: type(typeValue),
	scale(1, 1, 1),
	active(false),
	mass(1.f),
	dir(1, 0, 0),
	angularVelocity(0.f),
	momentOfIntertia(1.f),
	missle_target(nullptr),
	cross(0),
	shoot_bounce_time(0),
	normal(0,0,0)
{
}

GameObject::~GameObject()
{
}