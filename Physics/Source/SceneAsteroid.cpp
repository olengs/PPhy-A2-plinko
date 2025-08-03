#include "SceneAsteroid.h"
#include "GL\glew.h"
#include "Application.h"
#include <sstream>
#include "GameObject.h"

SceneAsteroid::SceneAsteroid()
{
}

SceneAsteroid::~SceneAsteroid()
{
}

void SceneAsteroid::Init()
{
	SceneBase::Init();

	//Calculating aspect ratio
	m_worldHeight = 100.f;
	m_worldWidth = m_worldHeight * (float)Application::GetWindowWidth() / Application::GetWindowHeight();

	//Physics code here
	m_speed = 1.f;
	
	Math::InitRNG();

	//Exercise 2a: Construct 100 GameObject with type GO_ASTEROID and add into m_goList
	for (int i = 0; i < 100; ++i) {
		m_goList.emplace_back(new GameObject(GameObject::GO_ASTEROID));
	}

	//Exercise 2b: Initialize m_lives and m_score
	m_lives = 20;
	m_score = 0;

	//Exercise 2c: Construct m_ship, set active, type, scale and pos
	m_ship = new GameObject(GameObject::GO_SHIP);
	m_ship->active = true;
	m_ship->scale.Set(3, 3, 3);
	m_ship->mass = 5.f;
	m_ship->pos.Set(m_worldWidth/2,m_worldHeight/2);
	m_bullet_bounce_time = 0;
	m_missile_bounce_time = 0;
	black_hole_bounce_time = 0;

	level = 0;
	asteroid_prevspawn = 0;
	enemy_prevspawn = 0;
	level1_clear = 0;
	killed_enemies = 0;
	enemy_on_field = 0;
	cloak = 0; 
	buddy = 0;
	cloak_active_time = 0;

	m_ship->momentOfIntertia = m_ship->mass * m_ship->scale.x * m_ship->scale.x;
	enginesInit();

	buddy_displacements[0].Set(-m_ship->scale.x / 2 - 4, m_ship->scale.y / 2 + 4, 0);
	buddy_displacements[1].Set(m_ship->scale.x / 2 + 4, m_ship->scale.y / 2 + 4, 0);
	buddy_displacements[2].Set(-m_ship->scale.x / 2 - 4, -m_ship->scale.y / 2 - 4, 0);
	buddy_displacements[3].Set(m_ship->scale.x / 2 + 4, -m_ship->scale.y / 2 - 4, 0);
	buddy_types[0] = buddy_types[1] = buddy_types[2] = buddy_types[3] = 0;
	for (int i = 0; i < 4; ++i) {
		buddy_spot_active[i] = false;
	}

	boss = new GameObject(GameObject::GO_BOSS_SHIP);
	boss->pos.Set(m_worldWidth / 2, m_worldHeight, 0);
	boss->vel.Set(0, -5, 0);
	boss->scale.Set(10);
	boss->hp = 50;
	boss->active = false;
	boss->dir.Set(1, 0, 0);
	boss->angularVelocity = 3;
	//boss->active = true;
	boss_bullet_spawn = 0;
	boss_engine.Set(-boss->scale.x / 2, boss->scale.y / 2, 0);
	boss_torque = 0;
	boss_turning_direction = 0;
	boss->momentOfIntertia = boss->mass * boss->scale.x * boss->scale.x;

	repulsor = 0;
}

GameObject* SceneAsteroid::FetchGO()
{
	//Exercise 3a: Fetch a game object from m_goList and return it
	for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it)
	{
		GameObject* go = (GameObject*)*it;

		if (go->active == false)
		{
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

void SceneAsteroid::enginesInit()
{
	engines[0].Set(m_ship->scale.x / 2, 0, 0);
	engines[1].Set(-m_ship->scale.x / 2, m_ship->scale.y / 2, 0);
	engines[2].Set(-m_ship->scale.x / 2, 0, 0);
	engines[3].Set(-m_ship->scale.x / 2, -m_ship->scale.y / 2, 0);
}

void SceneAsteroid::reset()
{
	enginesInit();
	for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it) {
		GameObject* go = (GameObject*)*it;
		if (go->active) {
			go->active = false;
		}
	}
	m_ship->pos.Set(m_worldWidth / 2, m_worldHeight / 2);
	m_ship->vel.SetZero();
	m_ship->dir.Set(1, 0, 0);
	m_ship->angularVelocity = 0;
}

template<size_t N>
GameObject* SceneAsteroid::GetNearestGO(GameObject* go, GameObject::GAMEOBJECT_TYPE (&foo)[N])
{
	float prevDist = 0;
	GameObject* nearest = nullptr;
	for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it)
	{
		GameObject* go2 = (GameObject*)*it;
		if (!go2->active) {
			continue;
		}
		bool istype = 0;
		for (int i = 0; i < N; ++i) {
			if (go2->type == foo[i]) {
				istype = 1;
				break;
			}
		}
		if (!istype) {
			continue;
		}
		float dist = (go->pos - go2->pos).Length();
		if (dist < prevDist || prevDist == 0.f) {
			prevDist = dist;
			nearest = go2;
		}
	}
	return nearest;
}

template<size_t N>
int SceneAsteroid::getObjectCount(GameObject::GAMEOBJECT_TYPE(&foo)[N])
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

void SceneAsteroid::Update(double dt)
{
	SceneBase::Update(dt);

	//Calculating aspect ratio
	m_worldHeight = 100.f;
	m_worldWidth = m_worldHeight * (float)Application::GetWindowWidth() / Application::GetWindowHeight();
	m_ship->dir.Normalize();
	
	if(Application::IsKeyPressed('9'))
	{
		m_speed = Math::Max(0.f, m_speed - 0.1f);
	}
	if(Application::IsKeyPressed('0'))
	{
		m_speed += 0.1f;
	}
	m_force.SetZero();
	//Exercise 6: set m_force values based on WASD
	if(Application::IsKeyPressed('W'))
	{
		m_force = m_ship->dir * 100;
		m_torque = m_force.Cross(engines[2]);
	}
	if(Application::IsKeyPressed('A'))
	{
		m_force = m_ship->dir * 5;
		m_torque = m_force.Cross(engines[3]);
	}
	if(Application::IsKeyPressed('S'))
	{
		m_force = m_ship->dir * -100;
		m_torque = m_force.Cross(engines[0]);
	}
	if(Application::IsKeyPressed('D'))
	{
		m_force = m_ship->dir * 5;
		m_torque = m_force.Cross(engines[1]);
	}
	//Exercise 8: use 2 keys to increase and decrease mass of ship
	if (Application::IsKeyPressed('7')) 
	{
		m_ship->mass -= 5 * dt;
		m_ship->mass = Math::Max(0.1f, m_ship->mass);
		m_ship->momentOfIntertia = m_ship->mass * m_ship->scale.x * m_ship->scale.x;
	}
	if (Application::IsKeyPressed('8')) 
	{
		m_ship->mass += 5 * dt;
		m_ship->mass = Math::Min(m_ship->mass, 10.f);
		m_ship->momentOfIntertia = m_ship->mass * m_ship->scale.x * m_ship->scale.x;
	}
	//Exercise 11: use a key to spawn some asteroids
	if (GetTickCount() * 0.001f - cloak_bounce_time > CLOAK_SPAWN_RATE) {
		cloak_bounce_time = GetTickCount() * 0.001f;
		GameObject* go = FetchGO();
		go->active = true;
		go->type = GameObject::GAMEOBJECT_TYPE::GO_CLOAK_POWER;
		go->scale.Set(1);
		go->pos.Set(Math::RandFloatMinMax(0, m_worldWidth), Math::RandFloatMinMax(0, m_worldHeight),0);
		go->vel.Set(Math::RandFloatMinMax(-5, 5), Math::RandFloatMinMax(-5, 5), 0);
	}

	if (level == 0 && GetTickCount() * 0.001f - asteroid_prevspawn > ASTEROID_SPAWN) {
		asteroid_prevspawn = GetTickCount() * 0.001f;
		GameObject* go = FetchGO();
		go->active = true;
		go->type = GameObject::GAMEOBJECT_TYPE::GO_ASTEROID;
		go->scale.Set((float)pow(2, Math::RandIntMinMax(1, 3)));
		go->pos.Set(Math::RandFloatMinMax(0, m_worldWidth), Math::RandFloatMinMax(0, m_worldHeight), 0);
		go->vel.Set(Math::RandFloatMinMax(-5, 5), Math::RandFloatMinMax(-5, 5), 0);
		go->hp = go->scale.x;
	}

	//Exercise 16: limit the spawn rate of bullets	
	//Exercise 15: use a key to spawn a bullet
	if (Application::IsKeyPressed('K') && (GetTickCount() * 0.001f - m_bullet_bounce_time) > BULLET_SPAWN_RATE)
	{
		m_bullet_bounce_time = GetTickCount() * 0.001f;
		GameObject* go = FetchGO();
		go->active = true;
		go->type = GameObject::GAMEOBJECT_TYPE::GO_BULLET;
		go->scale.Set(1, 1, 1);
		go->pos = m_ship->pos;
		go->vel = m_ship->dir.Normalized() * BULLET_SPEED * m_speed;
	}
	if (level == 0 && GetTickCount() * 0.001f - enemy_prevspawn > ENEMY_SPAWN && enemy_on_field <= LEVEL_1_MAX_ENEMY) {
		enemy_prevspawn = GetTickCount() * 0.001f;
		GameObject* go = FetchGO();
		go->active = true;
		go->type = GameObject::GAMEOBJECT_TYPE::GO_ENEMY;
		go->scale.Set(1, 1, 1);
		go->pos.Set(Math::RandFloatMinMax(0, m_worldWidth), Math::RandFloatMinMax(m_worldHeight / 2, m_worldHeight), 0);
		go->vel.Set(Math::RandFloatMinMax(0, 5), Math::RandFloatMinMax(0, 5),0);
		go->dir = go->vel.Normalize();
	}
	//if ((GetTickCount() * 0.001f - black_hole_bounce_time) > BLACK_HOLE_SPAWN) {
	//	black_hole_bounce_time = GetTickCount() * 0.001f;
	//	GameObject* go = FetchGO();
	//	go->active = true;
	//	go->type = GameObject::GAMEOBJECT_TYPE::GO_BLACKHOLE;
	//	go->scale.Set(6, 6, 6);
	//	go->mass = 500;
	//	go->hp = 5;
	//	go->pos.Set(Math::RandFloatMinMax(0, m_worldWidth), Math::RandFloatMinMax(m_worldHeight / 2, m_worldHeight), 0);
	//	//go->vel = Vector3(0, -1, 0) * Math::RandFloatMinMax(0, 5);
	//}
	if (!repulsor && Application::IsKeyPressed('N') && (GetTickCount() * 0.001f - bubble_bounce_time) > BUBBLE_SPAWN) {
		bubble_bounce_time = GetTickCount() * 0.001f;
		repulsor = 1;
		GameObject* go = FetchGO();
		go->active = true;
		go->type = GameObject::GAMEOBJECT_TYPE::GO_BUBBLE;
		go->scale.Set(10);
		go->mass = 500;
		go->hp = 3;
		go->pos = m_ship->pos;
		go->shoot_bounce_time = GetTickCount() * 0.001f;
	}
	if (GetTickCount() * 0.001f - buddy_bounce_time > BUDDY_SPAWN_RATE) {
		buddy_bounce_time = GetTickCount() * 0.001f;
		GameObject* go = FetchGO();
		go->active = true;
		go->type = GameObject::GAMEOBJECT_TYPE::GO_BUDDY_POWER;
		go->scale.Set(1);
		go->pos.Set(Math::RandFloatMinMax(0, m_worldWidth), Math::RandFloatMinMax(0, m_worldHeight), 0);
		go->vel.Set(Math::RandFloatMinMax(-5, 5), Math::RandFloatMinMax(-5, 5), 0);
	}
	if (buddy) {
		buddy = 0;
		for (int i = 0; i < 4; ++i) {
			if (buddy_spot_active[i] == false) {
				GameObject* go = FetchGO();
				go->active = true;
				//go->pos = m_ship->pos + buddy_displacements[i];
				go->pos.Set(Math::RandFloatMinMax(0, m_worldWidth), Math::RandFloatMinMax(m_worldHeight / 2, m_worldHeight), 0);
				go->type = GameObject::GO_BUDDY;
				go->vel.SetZero();
				go->scale.Set(1);
				buddy_spot_active[i] = true;
				buddy_ships[i] = go;
				buddy_types[i] = Math::RandIntMinMax(1, 2);
				break;
			}
		}
	}
	if (killed_enemies >= LEVEL_1_MAX_ENEMY && level == 0) {
		level = 1;
		reset();
		boss->active = true;
		for (int i = 0; i < 4; ++i) {
			buddy_spot_active[i] = 0;
		}
		std::cout << "level up";
	}


	//Mouse Section
	static bool bLButtonState = false;
	if(!bLButtonState && Application::IsMousePressed(0))
	{
		bLButtonState = true;
		std::cout << "LBUTTON DOWN" << std::endl;
	}
	else if(bLButtonState && !Application::IsMousePressed(0))
	{
		bLButtonState = false;
		std::cout << "LBUTTON UP" << std::endl;
	}
	static bool bRButtonState = false;
	if(!bRButtonState && Application::IsMousePressed(1))
	{
		bRButtonState = true;
		std::cout << "RBUTTON DOWN" << std::endl;
	}
	else if(bRButtonState && !Application::IsMousePressed(1))
	{
		bRButtonState = false;
		std::cout << "RBUTTON UP" << std::endl;
	}

	if (Application::IsKeyPressed('J') && (GetTickCount() * 0.001f - m_missile_bounce_time) > MISSILE_SPAWN_RATE) {
		m_missile_bounce_time = GetTickCount() * 0.001f;
		m_bullet_bounce_time -= 1.f;
		GameObject* go = FetchGO();
		go->type = GameObject::GAMEOBJECT_TYPE::GO_MISSILE;
		go->active = true;
		go->pos = m_ship->pos;
		go->vel = m_ship->dir * MISSILE_SPEED;
		go->scale.Set(2, 2, 2);
		go->missle_target = nullptr;
	}

	//Physics Simulation Section

	//Exercise 7: Update ship's velocity based on m_force
	m_ship->vel += m_force * (1 / m_ship->mass) * dt * m_speed;
	if (m_ship->vel.Length() > MAX_SPEED) {
		m_ship->vel = m_ship->vel.Normalize()*MAX_SPEED;
	}
	m_ship->pos += m_ship->vel * dt;

	m_ship->angularVelocity += m_torque.z / m_ship->momentOfIntertia * 1.5 * dt * m_speed;
	if (m_ship->angularVelocity < -50 || m_ship->angularVelocity > 50) {
		m_ship->angularVelocity = Math::Clamp(m_ship->angularVelocity, -50.f, 50.f);
	}
	float angle = m_ship->angularVelocity * dt * m_speed;
	Vector3 temp = m_ship->dir;
	m_ship->dir.x = temp.x * cos(angle) - temp.y * sin(angle);
	m_ship->dir.y = temp.x * sin(angle) + temp.y * cos(angle);
	for (int i = 0; i < 4; ++i) {
		engines[i].Set(engines[i].x * cos(angle) - engines[i].y * sin(angle), engines[i].x * sin(angle) + engines[i].y * cos(angle),0);
	}
	m_force.SetZero();
	m_torque.SetZero();
	if (m_ship->vel.IsZero()) 
	{
		m_ship_rotate = 180;
	}
	else
	{
		m_ship_rotate = Math::RadianToDegree(acos(m_ship->vel.Normalized().Dot(Vector3(0, -1, 0))));
		if (m_ship->vel.x < 0) {
			m_ship_rotate = -m_ship_rotate;
		}
	}

	if (boss->active) {
		boss->pos += boss->vel * dt * m_speed;
		if (boss->dir.x > 0.f)
			boss_turning_direction = 0;
		if (boss->dir.x < 0.f)
			boss_turning_direction = 1;
		Vector3 force = boss->dir * 0.5;
		boss_torque = force.Cross(boss_engine);
		boss->angularVelocity += boss_torque.z / boss->momentOfIntertia * 1.5 * dt * m_speed;
		if (GetTickCount() * 0.001f - boss_bullet_spawn > BOSS_BULLET_SPAWN_RATE) {
			boss_bullet_spawn = GetTickCount() * 0.001f;
			GameObject* go = FetchGO();
			go->type = GameObject::GO_ENEMY_BULLET;
			go->active = true;
			go->pos = boss->pos;
			go->vel = boss->dir * BULLET_SPEED;
			go->scale.Set(1);
			float theta = boss->angularVelocity * dt * m_speed;
			boss->dir.Set(boss->dir.x * cos(theta) - boss->dir.y * sin(theta),
				boss->dir.x * sin(theta) + boss->dir.y * cos(theta), 0);
		}
		if (boss->pos.y <  m_worldHeight * 0.75) {
			boss->vel.SetZero();
		}
		if (boss->hp <= 0) {
			SceneGameOver::sendHighScore(m_score);
			SceneGameOver::setwinorloss(1);
			Application::changesceneno(2);
		}
	}

	if (cloak) {

		if (GetTickCount() * 0.001f - cloak_active_time > 3.0f) {
			cloak = 0;
		}
	}

	//Exercise 9: wrap ship position if it leaves screen
	if (m_ship->pos.x > m_worldWidth)
	{
		m_ship->pos.x -= m_worldWidth;
	}
	if (m_ship->pos.y > m_worldHeight) 
	{
		m_ship->pos.y -= m_worldHeight;
	}
	if (m_ship->pos.y < 0) 
	{
		m_ship->pos.y += m_worldHeight;
	}
	if (m_ship->pos.x < 0) 
	{
		m_ship->pos.x += m_worldWidth;
	}
	if (m_lives <= 0) {
		SceneGameOver::sendHighScore(m_score);
		Application::changesceneno(2);
	}
	int count = 0;


	for(std::vector<GameObject *>::iterator it = m_goList.begin(); it != m_goList.end(); ++it)
	{
		++count;
		GameObject *go = (GameObject *)*it;
		if(go->active)
		{
			go->pos += go->vel * dt * m_speed;
			if (go->type == GameObject::GAMEOBJECT_TYPE::GO_ENEMY) {
				if (go->pos.x > m_worldWidth)
				{
					go->pos.x -= m_worldWidth;
				}
				if (go->pos.y > m_worldHeight)
				{
					go->pos.y -= m_worldHeight;
				}
				if (go->pos.y < 0)
				{
					go->pos.y += m_worldHeight;
				}
				if (go->pos.x < 0)
				{
					go->pos.x += m_worldWidth;
				}
			}
			
			if (go->type == GameObject::GAMEOBJECT_TYPE::GO_ENEMY && (GetTickCount() * 0.001f - go->shoot_bounce_time > ENEMY_BULLET_SPAWN_RATE) 
				&& !cloak) {
				angle = 45;
				go->shoot_bounce_time = GetTickCount() * 0.001f;
				GameObject* bullet = FetchGO();
				bullet->type = GameObject::GAMEOBJECT_TYPE::GO_ENEMY_BULLET;
				bullet->active = true;
				bullet->pos = go->pos;
				bullet->vel = go->dir * BULLET_SPEED * m_speed;
				bullet->scale.Set(1);
				float angle = Math::DegreeToRadian(45);
				bullet->dir.Set(go->dir.x* cos(angle) - go->dir.y * sin(angle),
					go->dir.x* sin(angle) + go->dir.y * cos(angle), 0);
				angle = 0;
			}

			//missile
			if (go->type == GameObject::GAMEOBJECT_TYPE::GO_MISSILE) {
				static GameObject::GAMEOBJECT_TYPE types[2] = {GameObject::GAMEOBJECT_TYPE::GO_ENEMY,GameObject::GAMEOBJECT_TYPE::GO_ASTEROID};
				if (go->missle_target != nullptr)
					go->missle_target->cross = 0;
				go->missle_target = GetNearestGO(go,types);
				if (boss->active) {
					if (go->missle_target == nullptr || (go->pos - boss->pos).LengthSquared() < (go->pos - go->missle_target->pos).LengthSquared()) {
						go->missle_target = boss;
					}
				}
				if (go->missle_target != nullptr) {
					go->missle_target->cross = 1;
					go->vel += (go->missle_target->pos - go->pos);
					go->vel.Normalize();
					go->vel *= MISSILE_SPEED;
				}
				if (boss->active) {
					if ((boss->pos - go->pos).Length() < boss->scale.x + go->scale.x) {
						boss->hp -= 5;
						go->active = false;
					}
				}
			}

			if (go->type == GameObject::GO_BUDDY) {
				for (int i = 0; i < 4; ++i) {
					if (buddy_ships[i] == go) {
						if (GetTickCount() * 0.001f - go->shoot_bounce_time > BULLET_SPAWN_RATE) {
							go->shoot_bounce_time = GetTickCount() * 0.001f;
							GameObject* bullet = FetchGO();
							bullet->active = true;
							switch (buddy_types[i]) {
							case 1:
								bullet->type = GameObject::GO_BULLET;
								bullet->pos = go->pos;
								bullet->vel = m_ship->dir * BULLET_SPEED * m_speed;
								bullet->scale.Set(1);
								go->shoot_bounce_time += 0.5f;
								break;
							case 2:
								bullet->type = GameObject::GO_MISSILE;
								bullet->pos = go->pos;
								bullet->vel = m_ship->dir * MISSILE_SPEED * m_speed;
								bullet->scale.Set(2);
								go->shoot_bounce_time += 4.f;
							}
						}
						try {
							if ((go->pos - m_ship->pos - buddy_displacements[i]).Length() > go->scale.x + 0.9f) {
								go->vel = (m_ship->pos + buddy_displacements[i] - go->pos).Normalized() * BUDDY_SPEED;
							}
							else {
								go->vel = (m_ship->pos + buddy_displacements[i] - go->pos).Normalized() * BUDDY_SPEED * 0.1f;

							}
						}
						catch (DivideByZero) {
							go->vel = 0;
						}
					}
				}
			}

			//Exercise 12: handle collision between GO_SHIP and GO_ASTEROID using simple distance-based check
			if ((go->type == GameObject::GAMEOBJECT_TYPE::GO_ASTEROID 
				|| go->type == GameObject::GAMEOBJECT_TYPE::GO_ENEMY 
				|| go->type == GameObject::GAMEOBJECT_TYPE::GO_ENEMY_BULLET
				)
				&& (m_ship->pos - go->pos).Length() < m_ship->scale.x + go->scale.x) {
				m_ship->pos.Set(m_worldWidth / 2, m_worldHeight / 2);
				m_ship->vel.SetZero();
				m_ship->dir.Set(1, 0, 0);
				m_ship->angularVelocity = 0;
				enginesInit();
				--m_lives;
				go->active = 0;
			}

			if (go->type == GameObject::GAMEOBJECT_TYPE::GO_BLACKHOLE) {
				for (std::vector<GameObject*>::iterator it2 = m_goList.begin(); it2 != m_goList.end(); ++it2) {
					GameObject* go2 = (GameObject*)*it2;
					if (go2->type == GameObject::GAMEOBJECT_TYPE::GO_BLACKHOLE) {
						continue;
					}
					if (go2->active) {
						if ((go2->pos - go->pos).Length() < go->scale.x * 4 + go2->scale.x) {
							float Force = BIG_G * (go->mass * go2->mass) / (go->pos - go2->pos).LengthSquared();
							go2->vel = go2->vel + (go->pos - go2->pos) * (Force / go2->mass);
							float maxspeed = Math::Clamp(go2->vel.Length(), 0.f, 40.f);
							go2->vel = go2->vel.Normalize() * maxspeed;
						}
						if ((go->pos - go2->pos).Length() < go->scale.x + go2->scale.x) {
							--go->hp;
							if (go->hp <= 0) {
								go->active = false;
							}
							go2->active = false;
						}
					}
					
				}
				if ((m_ship->pos - go->pos).Length() < go->scale.x * 4 + m_ship->scale.x) {
					float Force = BIG_G * (go->mass * m_ship->mass) / (go->pos - m_ship->pos).LengthSquared();
					m_ship->vel = m_ship->vel + (go->pos - m_ship->pos) * (Force / m_ship->mass);

				}
				if ((m_ship->pos - go->pos).Length() < (go->scale.x + m_ship->scale.x)) {
					m_ship->pos.Set(m_worldWidth / 2, m_worldHeight / 2);
					m_ship->dir.Set(1, 0, 0);
					m_ship->vel.SetZero();
					enginesInit();
					--m_lives;
				}
			}

			if (go->type == GameObject::GO_BUBBLE) {
				if (GetTickCount() * 0.001f - go->shoot_bounce_time > BUBBLE_ACTIVE_TIME) {
					go->active = false;
				}
				go->pos = m_ship->pos;
				for (std::vector<GameObject*>::iterator it2 = m_goList.begin(); it2 != m_goList.end(); ++it2) {
					GameObject* go2 = (GameObject*)*it2;
					if (go2 == go) {
						continue;
					}
					if (go2->type == GameObject::GO_BULLET || go2->type == GameObject::GO_BUDDY || go2->type == GameObject::GO_MISSILE 
						|| go2->type == GameObject::GO_BLACKHOLE) {
						continue;
					}					

					if (go2->active) {
						if ((go2->pos - go->pos).Length() < (go->scale.x + go2->scale.x) * 2) {
							float Force = BIG_G * (go->mass * go2->mass) / (go->pos - go2->pos).LengthSquared();
							go2->vel = go2->vel - (go->pos - go2->pos) * (Force / go2->mass);
							float maxspeed = Math::Clamp(go->vel.Length(), -20.f, 20.f);
							maxspeed = Math::Clamp(go2->vel.Length(), -20.f, 20.f);
							go2->vel = go2->vel.Normalize() * maxspeed;
						}
						if ((go->pos - go2->pos).Length() < go->scale.x + go2->scale.x) {
							--go->hp;
							if (go->hp <= 0) {
								go->active = false;
							}
							go2->active = false;
						}
					}
				}
					
			}

			//Exercise 13: asteroids should wrap around the screen like the ship
			if (go->type == GameObject::GAMEOBJECT_TYPE::GO_ASTEROID) {
				if (go->pos.x > m_worldWidth)
				{
					go->pos.x = 0;
				}
				if (go->pos.y > m_worldHeight)
				{
					go->pos.y = 0;
				}
				if (go->pos.y < 0)
				{
					go->pos.y = m_worldHeight;
				}
				if (go->pos.x < 0)
				{
					go->pos.x = m_worldWidth;
				}
			}

			//Exercise 16: unspawn bullets when they leave screen
			if (go->type == GameObject::GAMEOBJECT_TYPE::GO_BULLET || go->type == GameObject::GAMEOBJECT_TYPE::GO_ENEMY_BULLET ||
				go->type == GameObject::GAMEOBJECT_TYPE::GO_MISSILE || go->type == GameObject::GAMEOBJECT_TYPE::GO_CLOAK_POWER ||
				go->type == GameObject::GAMEOBJECT_TYPE::GO_BUDDY_POWER) {
				if (go->pos.x > m_worldWidth || go->pos.y > m_worldHeight || go->pos.y < 0 || go->pos.x < 0) 
				{
					go->active = false;
				}
			}

			if (go->type == GameObject::GAMEOBJECT_TYPE::GO_MISSILE) {
				for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it)
				{
					GameObject* go2 = (GameObject*)*it;
					if (!(go2->active)) {
						continue;
					}
					if ((go2->type == GameObject::GAMEOBJECT_TYPE::GO_ASTEROID || go2->type == GameObject::GAMEOBJECT_TYPE::GO_ENEMY)
					&& (go->pos-go2->pos).Length() < go->scale.x + go2->scale.x){
						go->active = false;
						go2->active = false;
						go2->cross = 0;
						++killed_enemies;
						m_score += 2;
						break;
					}
				}
			}
			if (go->type == GameObject::GO_BULLET) {
				for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it)
				{
					GameObject* go2 = (GameObject*)*it;
					if (go2->active) {
						if (go2->type == GameObject::GO_ENEMY && (go2->pos - go->pos).Length() < (go2->scale.x + go->scale.x)) {
							--go2->hp;
							go->active = false;
							if (go2->hp <= 0) {
								go2->active = false;
								++killed_enemies;
								m_score += 10;
							}
						}
					}
				}
				if (boss->active) {
					if ((boss->pos - go->pos).Length() < (boss->scale.x + go->scale.x)) {
						boss->hp -= 1;
						go->active = false;
					}
				}
			}

			if (go->type == GameObject::GO_BUDDY_POWER) {
				for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it)
				{
					GameObject* go2 = (GameObject*)*it;
					if (go2->active) {
						if (go2->type == GameObject::GO_BULLET && (go2->pos - go->pos).Length() < (go2->scale.x + go->scale.x)) {
							buddy = true;
							go->active = false;
							go2->active = false;
						}
					}
				}
				if ((m_ship->pos - go->pos).Length() < (m_ship->scale.x + go->scale.x)){
					buddy = true;
					go->active = false;
				}
			}

			if (go->type == GameObject::GO_CLOAK_POWER) {
				for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it)
				{
					GameObject* go2 = (GameObject*)*it;
					if (go2->active) {
						if (go2->type == GameObject::GO_BULLET && (go2->pos - go->pos).Length() < (go2->scale.x + go->scale.x)) {
							cloak = true;
							cloak_active_time = GetTickCount() * 0.001f;
							go->active = false;
							go2->active = false;
						}
					}
				}
				if ((m_ship->pos - go->pos).Length() < (m_ship->scale.x + go->scale.x)) {
					cloak = true;
					cloak_active_time = GetTickCount() * 0.001f;
					go->active = false;
				}
			}

			//Exercise 18: collision check between GO_BULLET and GO_ASTEROID
			for (std::vector<GameObject*>::iterator it = m_goList.begin(); it != m_goList.end(); ++it)
			{
				GameObject* go2 = (GameObject*)*it;
				if (go2->active && (go->type == GameObject::GAMEOBJECT_TYPE::GO_BULLET)
					&& go2->type == GameObject::GAMEOBJECT_TYPE::GO_ASTEROID 
					&& (go2->pos - go->pos).Length() < go2->scale.x + go->scale.x) 
				{
					//Ex19 Papa Asteroid section
					go->active = false;
					if (go2->hp > 0) {
						go2->hp -= 1;
					}
					else {
						++killed_enemies;
						go2->active = false;
						for (int i = 0; i < 2; ++i) {
							if (go2->scale.x * 0.5 < 2) {
								continue;
							}
							GameObject* GO = FetchGO();
							GO->active = true;
							GO->type = GameObject::GAMEOBJECT_TYPE::GO_ASTEROID;
							GO->pos = go2->pos;
							GO->scale.Set(go2->scale.x * 0.5, go2->scale.y * 0.5, go2->scale.z * 0.5);
							GO->vel.Set(Math::RandFloatMinMax(-5, 5), Math::RandFloatMinMax(-5, 5), 0);
							GO->hp = go2->scale.x * 0.5;
						}
					}
				}
			}
		}
	}
}

void SceneAsteroid::RenderGO(GameObject *go)
{

	switch(go->type)
	{
	case GameObject::GO_SHIP:
		//Exercise 4a: render a sphere with radius 1
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Rotate(90, 0, 0, 1);
		modelStack.Rotate(Math::RadianToDegree(atan2(m_ship->dir.y,m_ship->dir.x)), 0, 0, 1);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_SHIP], false);
		modelStack.PopMatrix();
		//Exercise 14a: render a ship texture or 3D ship model
		//Exercise 14b:	re-orientate the ship with velocity
		break;
	case GameObject::GO_ASTEROID:
		//Exercise 4b: render a cube with length 2
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		if (go->cross) {
			modelStack.PushMatrix();
			modelStack.Scale(2,2,2);
			RenderMesh(meshList[GEO_CROSS], false);
			modelStack.PopMatrix();
		}
		RenderMesh(meshList[GEO_ASTEROID], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_BULLET:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_BULLET], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_ENEMY:
		//Exercise 4a: render a sphere with radius 1
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		//modelStack.Rotate(Math::RadianToDegree(atan2(go->vel.y, go->vel.x)), 0, 0, 1);
		modelStack.Rotate(Math::RadianToDegree(atan2(go->dir.y, go->dir.x)) + 90, 0, 0, 1);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		if (go->cross) {
			modelStack.PushMatrix();
			modelStack.Scale(3, 3, 3);
			RenderMesh(meshList[GEO_CROSS], false);
			modelStack.PopMatrix();
		}
		RenderMesh(meshList[GEO_SHIP], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_ENEMY_BULLET:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_BULLET], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_MISSILE:
		modelStack.PushMatrix();		
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_BALL], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_BLACKHOLE:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_BALL], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_BUBBLE:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_BUBBLE], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_BUDDY:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Rotate(Math::RadianToDegree(atan2(m_ship->dir.y, m_ship->dir.x)) + 90, 0, 0, 1);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_SHIP], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_BUDDY_POWER:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_BUDDY_POWER], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_CLOAK_POWER:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Scale(go->scale.x, go->scale.y, go->scale.z);
		RenderMesh(meshList[GEO_CLOAK_POWER], false);
		modelStack.PopMatrix();
		break;
	case GameObject::GO_BOSS_SHIP:
		modelStack.PushMatrix();
		modelStack.Translate(go->pos.x, go->pos.y, go->pos.z);
		modelStack.Rotate(Math::RadianToDegree(atan2(boss->dir.y, boss->dir.x)), 0, 0, 1);
		modelStack.Scale(go->scale.x * 2, go->scale.y * 2, go->scale.z);
		RenderMesh(meshList[GEO_BOSS], false);
		modelStack.PopMatrix();
		break;
	}


}

void SceneAsteroid::Render()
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
	RenderGO(m_ship);
	if (boss->active) {
		RenderGO(boss);
	}

	std::ostringstream ss;
	//On screen text

	//Exercise 5a: Render m_lives, m_score
	ss.str("");
	ss.precision(3);
	ss << "Lives: " << m_lives;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 3, 0, 9);
	ss.str("");
	ss.precision(3);
	ss << "Score: " << m_score;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 3, 0, 12);
	//Exercise 5b: Render position, velocity & mass of ship

	ss.str("");
	ss.precision(3);
	ss << "Speed: " << m_speed;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 3, 0, 6);
	
	ss.str("");
	ss.precision(5);
	ss << "FPS: " << fps;
	RenderTextOnScreen(meshList[GEO_TEXT], ss.str(), Color(0, 1, 0), 3, 0, 3);
}

void SceneAsteroid::Exit()
{
	SceneBase::Exit();
	//Cleanup GameObjects
	while(m_goList.size() > 0)
	{
		GameObject *go = m_goList.back();
		delete go;
		m_goList.pop_back();
	}
	if(m_ship)
	{
		delete m_ship;
		m_ship = NULL;
	}
}
