#include "Enemy.h"
#include <random>
using namespace KamataEngine;
using namespace MathUtility;
// 敵の復活位置をランダムに決定するための乱数生成器
std::random_device seedGenerator2;
std::mt19937 randomEngine2(seedGenerator2());
// Y座標を-1.0～1.0の範囲でランダムに生成する
std::uniform_real_distribution<float> distribution2(-1.0f, 1.0f);

// 敵の初期化
void Enemy::Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, KamataEngine::Vector3& position)
{ 
	// 使用するモデルとカメラを設定する
	model_ = model; 
	camera_ = camera;

	// ワールド変換データを初期化する
	worldTransform_.Initialize();
	// 敵の向きを設定する
	worldTransform_.rotation_.y = std::numbers::pi_v<float> / -2.0f;
	// 敵の初期位置を設定する
	worldTransform_.translation_ = position;

	// ワールド変換行列を更新する
	worldTransform_.UpdateMatrix();


}
// 敵の更新処理
void Enemy::Update()
{

	// 敵が倒されている場合の処理
	if (E_Dead_) 
	{
		// 復活までの時間をカウントダウンする
		respawnTimer--;
		// 復活時間が0以下になった場合
		if (respawnTimer <= 0)
		{
			// 死亡状態を解除する
			E_Dead_ = false;
			// 復活タイマーを初期値に戻す
			respawnTimer = 120;
			// X座標を12、Y座標をランダムな位置に設定して復活させる
			worldTransform_.translation_ = {12.0f, distribution2(randomEngine2) * 5.0f, 0.0f};
		}
		// 復活処理中は以降の更新を行わない
		return;
	}


	// 敵が生存している場合はワールド変換行列を更新する
	worldTransform_.UpdateMatrix();
}
// 敵の描画処理
void Enemy::Draw() 
{
	// 敵が倒されている場合は描画しない
	if (E_Dead_)
	{
		return;
	}
	// 敵のモデルをカメラを使用して描画する
	model_->Draw(worldTransform_, *camera_);
}
// デストラクタ
Enemy::~Enemy()
{

}

// 敵のワールド座標を取得する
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
// 敵の当たり判定用AABBを取得する
AABB Enemy::GetAABB()
{
	// 敵のワールド座標を取得する
	KamataEngine::Vector3 worldPos = GetWorldPosition();

	AABB aabb;
	// 敵の中心座標を基準に当たり判定の最小値を設定する
	aabb.min = {worldPos.x - kWidth / 2.0f, worldPos.y - kHeight / 2.0f, worldPos.z - kWidth / 2.0f};
	// 敵の中心座標を基準に当たり判定の最大値を設定する
	aabb.max = {worldPos.x + kWidth / 2.0f, worldPos.y + kHeight / 2.0f, worldPos.z + kWidth / 2.0f};

	return aabb;
}

// プレイヤーの弾と衝突した場合の処理
void Enemy::OnCollition(const P_Bullet* playerBullet)
{
	// 引数を使用していないことによる警告を防ぐ
	(void)playerBullet;
	// 敵を死亡状態にする
	E_Dead_ = true;
}

#pragma endregion


#pragma region 衝突判定 [ プレイヤーの範囲攻撃  <<===>>  敵 ]

// プレイヤーの範囲攻撃と衝突した場合の処理
void Enemy::OnCollition2(const AllRound* allRound)
{
	// 引数を使用していないことによる警告を防ぐ
	(void)allRound;
	// 敵を死亡状態にする
	E_Dead_ = true;
}

#pragma endregion