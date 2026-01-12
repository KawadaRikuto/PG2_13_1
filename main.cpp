#include <Novice.h>
#include<string.h>
#include "Enemy.h"

const char kWindowTitle[] = "LC1B_10_カワダ_リクト";

struct Player {
	float x, y;
};

struct Bullet {
	bool isActive;
	float x, y;
	float speed;
};

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	// プレイヤー
	Player player{ 640, 600 };

	// 弾
	Bullet bullet{};
	bullet.isActive = false;
	bullet.speed = 10.0f;

	// 敵3体
	Enemy enemies[3];
	enemies[0].Initialize(200, 200, 3.0f);
	enemies[1].Initialize(640, 300, -4.0f);
	enemies[2].Initialize(1000, 400, 2.5f);

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		// プレイヤー移動
		if (keys[DIK_A]) {
			player.x -= 5;
		}

		if (keys[DIK_D]) {
			player.x += 5;
		}

		if (keys[DIK_W]) {
			player.y -= 5;
		}

		if (keys[DIK_S]) {
			player.y += 5;
		}

		// 画面外に出ないように制限
		if (player.x < 0) {
			player.x = 0;
		}

		if (player.x > 1280) {
			player.x = 1280;
		}

		if (player.y < 0) {
			player.y = 0;
		}

		if (player.y > 720) {
			player.y = 720;
		}

		// 弾発射
		if (!bullet.isActive &&
			preKeys[DIK_SPACE] == 0 && keys[DIK_SPACE]) {
			bullet.isActive = true;
			bullet.x = player.x;
			bullet.y = player.y;
		}

		// 弾更新
		if (bullet.isActive) {
			bullet.y -= bullet.speed;
			if (bullet.y < 0) {
				bullet.isActive = false;
			}
		}

		// 敵更新
		for (int i = 0; i < 3; i++) {
			enemies[i].Update();
		}

		// 当たり判定
		if (bullet.isActive && Enemy::isAllActive) {
			for (int i = 0; i < 3; i++) {
				if (bullet.x > enemies[i].x - 25 &&
					bullet.x < enemies[i].x + 25 &&
					bullet.y > enemies[i].y - 25 &&
					bullet.y < enemies[i].y + 25) {
					bullet.isActive = false;
					Enemy::KillAll();
					break;
				}
			}
		}

		// 敵復活
		Enemy::UpdateRespawn();

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///
			
		// プレイヤー
		Novice::DrawEllipse(
			(int)player.x - 20,
			(int)player.y - 20,
			25,
			25,
			0.0f,
			0x00FF00FF,
			kFillModeSolid
		);

		// 弾
		if (bullet.isActive) {
			Novice::DrawEllipse(
				(int)bullet.x,
				(int)bullet.y,
				5,
				5,
				0.0f,
				0xFFFFFFFF,
				kFillModeSolid
			);
		}

		// 敵
		for (int i = 0; i < 3; i++) {
			enemies[i].Draw();
		}

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
