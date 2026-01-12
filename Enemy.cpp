#include "Enemy.h"
#include <Novice.h>

// 静的メンバ定義
bool Enemy::isAllActive = true;
int Enemy::respawnTimer = 0;

void Enemy::Initialize(float x_, float y_, float speed_) {
	x = x_;
	y = y_;
	speed = speed_;
}

void Enemy::Update() {
	if (!isAllActive) return;

	x += speed;

	if (x < 0 || x > 1280) {
		speed *= -1;
	}
}

void Enemy::Draw() const {
	if (!isAllActive) return;

	Novice::DrawEllipse(
		(int)x - 25,
		(int)y - 25,
		25,
		25,
		0.0f,
		RED,
		kFillModeSolid
	);
}

void Enemy::KillAll() {
	isAllActive = false;
	respawnTimer = kRespawnTime;
}

void Enemy::UpdateRespawn() {
	if (isAllActive) return;

	respawnTimer--;
	if (respawnTimer <= 0) {
		isAllActive = true;
	}
}

