#include "Enemy.h"
#include <random>
using namespace KamataEngine;
using namespace MathUtility;

std::random_device seedGenerator2;
std::mt19937 randomEngine2(seedGenerator2());
std::uniform_real_distribution<float> distribution2(-1.0f, 1.0f);


void Enemy::Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, KamataEngine::Vector3& position)
{ 
	model_ = model; 
	camera_ = camera;


	worldTransform_.Initialize();
	worldTransform_.rotation_.y = std::numbers::pi_v<float> / -2.0f;
	worldTransform_.translation_ = position;


	worldTransform_.UpdateMatrix();


}

void Enemy::Update()
{


	if (E_Dead_) 
	{
		respawnTimer--;

		if (respawnTimer <= 0)
		{
			E_Dead_ = false;
			respawnTimer = 120;

			worldTransform_.translation_ = {12.0f, distribution2(randomEngine2) * 5.0f, 0.0f};
		}

		return;
	}


	// アフィン変換行列
	//worldTransform_.matWorld_ = MakeAffineMatrix(worldTransform_.scale_, worldTransform_.rotation_, worldTransform_.translation_);
	// 行列を定数バッファに転送
	//worldTransform_.TransferMatrix();

	worldTransform_.UpdateMatrix();
}

void Enemy::Draw() 
{
	if (E_Dead_)
	{
		return;
	}
	
	model_->Draw(worldTransform_, *camera_);
}

Enemy::~Enemy()
{

}


KamataEngine::Vector3 Enemy::GetWorldPosition()
{
	// ワールド座標を入れる変数
	KamataEngine::Vector3 worldPos;
	// ワールド行列の平行移動成分を取得(ワールド座標)
	worldPos.x = worldTransform_.matWorld_.m[3][0];
	worldPos.y = worldTransform_.matWorld_.m[3][1];
	worldPos.z = worldTransform_.matWorld_.m[3][2];

	return worldPos;
}


#pragma region 衝突判定 [ プレイヤーの弾  <<===>>  敵 ]

AABB Enemy::GetAABB()
{
	KamataEngine::Vector3 worldPos = GetWorldPosition();

	AABB aabb;

	aabb.min = {worldPos.x - kWidth / 2.0f, worldPos.y - kHeight / 2.0f, worldPos.z - kWidth / 2.0f};
	aabb.max = {worldPos.x + kWidth / 2.0f, worldPos.y + kHeight / 2.0f, worldPos.z + kWidth / 2.0f};

	return aabb;
}

// 衝突応答
void Enemy::OnCollition(const P_Bullet* playerBullet)
{
	(void)playerBullet;
	E_Dead_ = true;
}

#pragma endregion


#pragma region 衝突判定 [ プレイヤーの範囲攻撃  <<===>>  敵 ]

// 衝突応答
void Enemy::OnCollition2(const AllRound* allRound)
{
	(void)allRound;
	E_Dead_ = true;
}

#pragma endregion