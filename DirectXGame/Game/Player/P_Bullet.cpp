#include "P_Bullet.h"

using namespace KamataEngine;
using namespace MathUtility;

// 弾の初期化
void P_Bullet::Initialize(KamataEngine::Model* model, const KamataEngine::Vector3& position, const KamataEngine::Vector3& velocity)
{
	// 使用するモデルを保存する
	model_ = model;
	model_P_Bullet_ = model;
	// 弾の移動方向と速度を保存する
	PB_velocity_ = velocity;
	// 弾のモデルを生成する
	model_P_Bullet_ = KamataEngine::Model::CreateFromOBJ("SkyBlue_Ball");
	// ワールド変換を初期化する
	worldTransform_.Initialize();
	// 弾の発射位置を設定する
	worldTransform_.translation_ = position;
}
// 弾の更新処理
void P_Bullet::Update()
{
	// 弾の生存時間を減らす
	deathTimer_--;
	// 生存時間が0以下になったら死亡フラグを立てる
	if (--deathTimer_ <= 0) 
	{
		isDead_pb_ = true;
	}

	// 座標を移動させる (1フレーム分の移動量を足し込む)
	worldTransform_.translation_.x += PB_velocity_.x;
	worldTransform_.translation_.y += PB_velocity_.y;
	
	// アフィン変換行列
	worldTransform_.matWorld_ = MakeAffineMatrix(worldTransform_.scale_, worldTransform_.rotation_, worldTransform_.translation_);
	// 行列を定数バッファに転送
	worldTransform_.TransferMatrix();
}
// 弾の描画処理
void P_Bullet::Draw(const KamataEngine::Camera& camera)
{
	// 弾のモデルを描画する
	model_P_Bullet_->Draw(worldTransform_, camera);
}






// 弾のワールド座標を取得する
KamataEngine::Vector3 P_Bullet::GetWorldPosition()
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

// 弾のAABBを取得する
AABB P_Bullet::GetAABB()
{
	// 弾のワールド座標を取得する
    KamataEngine::Vector3 worldPos = GetWorldPosition();

    AABB aabb;
	// 当たり判定の最小座標を計算する
    aabb.min = {worldPos.x - kWidth / 2.0f, worldPos.y - kHeight / 2.0f, worldPos.z - kWidth / 2.0f};
	// 当たり判定の最大座標を計算する
	aabb.max = {worldPos.x + kWidth / 2.0f, worldPos.y + kHeight / 2.0f, worldPos.z + kWidth / 2.0f};

    return aabb;
}

// 弾と敵の衝突応答
void P_Bullet::OnCollition(const Enemy* enemy)
{
	// 今回は敵の情報を使用しない
	(void)enemy;
	// 弾の死亡フラグを立てる
	isDead_pb_ = true;
}



#pragma endregion