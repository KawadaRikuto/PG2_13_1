#pragma once

class Enemy {
public:
	
	static bool isAllActive;
	static int respawnTimer;
	static const int kRespawnTime = 120;

	
	float x, y;
	float speed;

	void Initialize(float x_, float y_, float speed_);
	void Update();
	void Draw() const;

	static void UpdateRespawn();
	static void KillAll();
};
