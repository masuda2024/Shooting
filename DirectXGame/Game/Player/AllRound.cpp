#include "AllRound.h"

#include "cassert"
#include <algorithm>
#include <numbers>

#define NOMINMAX

using namespace KamataEngine;
using namespace MathUtility;
// 範囲攻撃の初期化
void AllRound::Initialize(Model* model,  KamataEngine::Vector3 position)
{
	// 範囲攻撃に使用するモデルを生成する
	model_AllRound_ = KamataEngine::Model::CreateFromOBJ("SkyBlue_Ball");
	// 引数で受け取ったモデルを保存する
	model_ = model;

	// 16個のパーティクルの初期位置と回転を設定する
	for (KamataEngine::WorldTransform& worldTransform : WorldTransforms_)
	{
		worldTransform.translation_ = position;
		worldTransform.rotation_.y = std::numbers::pi_v<float> / 2.0f;
	}

	// すべてのパーティクルのワールド変換を初期化する
	for (KamataEngine::WorldTransform& worldTransform : WorldTransforms_)
	{
		worldTransform.Initialize();
		worldTransform.translation_ = position;
	}
	// 色変更オブジェクトを初期化する
	objectColor_.Initialize();
	// 初期カラーを白色に設定する
	color_ = {1, 1, 1, 1};
}
// 範囲攻撃の更新処理
void AllRound::Update()
{
	// 各パーティクルのワールド行列を更新する
	for (KamataEngine::WorldTransform& worldTransform : WorldTransforms_)
	{
		// アフィン変換行列を作成する
		worldTransform.matWorld_ = MakeAffineMatrix(worldTransform.scale_, worldTransform.rotation_, worldTransform.translation_);
		// 行列を定数バッファに転送する
		worldTransform.TransferMatrix();
	}
	// 16個のパーティクルを円形に広がるように移動させる
	for (uint32_t i = 0; i < kNumParticles; i++)
	{
		// 基本となる速度ベクトル
		KamataEngine::Vector3 velocity = {kSpeed, 0, 0};
		// 回転角を計算する
		float angle = kAngleUnit * i;
		// Z軸まわり回転行列
		Matrix4x4 matrixRotation = MakeRotateZMatrix(angle);
		// 基本ベクトルを回転させて速度ベクトルを得る
		velocity = Transform(velocity, matrixRotation);
		// 移動処理
		WorldTransforms_[i].translation_ += velocity;
	}
	// カウンターを1フレーム分の秒数進める
	counter_ += 1.0f / 60.0f;
	// 経過時間に応じて透明度を下げる
	color_.w = std::clamp(1.0f - counter_ / kDuration, 0.0f, 1.0f);
	// 色変更オブジェクトに色の数値を設定する
	objectColor_.SetColor(color_);

	// 存続時間の上限に達したら
	if (counter_ >= kDuration)
	{
		counter_ = kDuration;
		// 終了扱いにする
		isFinished_ = true;
	}
	// 終了なら何もしない
	if (isFinished_) 
	{
		return;
	}
}
// 範囲攻撃の描画処理
void AllRound::Draw(const KamataEngine::Camera& camera)
{
	// 16個すべてのパーティクルを描画する
	for (KamataEngine::WorldTransform& worldTransform : WorldTransforms_)
	{
		model_AllRound_->Draw(worldTransform, camera, &objectColor_);
	}

	// 終了なら何もしない
	if (isFinished_)
	{
		return;
	}
}
// 範囲攻撃のワールド座標を取得する
KamataEngine::Vector3 AllRound::GetWorldPosition()
{
	// ワールド座標を入れる変数
	KamataEngine::Vector3 worldPos;
	// ワールド行列の平行移動成分を取得(ワールド座標)
	worldPos.x = worldTransform_.matWorld_.m[3][0];
	worldPos.y = worldTransform_.matWorld_.m[3][1];
	worldPos.z = worldTransform_.matWorld_.m[3][2];

	return worldPos;
}


#pragma region 衝突判定 [ プレイヤーの範囲攻撃  <<===>>  敵 ]
// 指定したパーティクルのAABBを取得する
AABB AllRound::GetAABB(int index) 
{
	// 配列の範囲外アクセスを防ぐ
	assert(index >= 0 && index < kNumParticles);

	// 指定した弾のワールド座標を取得
	KamataEngine::Vector3 worldPos = WorldTransforms_[index].translation_;

	AABB aabb;
	// 中心座標から当たり判定の最小座標を計算する
	aabb.min = {worldPos.x - kWidth / 2.0f, worldPos.y - kHeight / 2.0f, worldPos.z - kWidth / 2.0f};
	// 中心座標から当たり判定の最大座標を計算する
	aabb.max = {worldPos.x + kWidth / 2.0f, worldPos.y + kHeight / 2.0f, worldPos.z + kWidth / 2.0f};

	return aabb;
}

// 弾と敵の衝突応答
void AllRound::OnCollition2(const Enemy* enemy)
{
	// 今回は敵の情報を使用しない
	(void)enemy;
}

#pragma endregion