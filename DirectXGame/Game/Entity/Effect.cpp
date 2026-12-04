#include "Effect.h"

#include <algorithm>

using namespace KamataEngine;
// エフェクトの初期化
// モデル、回転角度、大きさ、発生位置、色を設定する
void Effect::Initialize(KamataEngine::Model* model, float rotate, float size, KamataEngine::Vector3 position, KamataEngine::Vector3 color)
{

	// 使用するモデルを設定する
	model_ = model;

	// ワールド変換の初期化
	worldTransform_.Initialize();

	// エフェクトの初期回転角度を設定する
	worldTransform_.rotation_.z = rotate;
	// エフェクトの大きさを設定する
	worldTransform_.scale_ = {0.32f, size / 0.5f, 1.0f};
	// エフェクトの発生位置を設定する
	worldTransform_.translation_ = position;
	// 色変更オブジェクトを初期化する

	objectColor_.Initialize();
	// 引数で受け取った色を設定する
	// アルファ値は1にして完全に表示する
	color_ = {color.x, color.y, color.z, 1};
}
// エフェクトの更新処理
void Effect::Update() 
{
	// エフェクトが終了している場合は更新しない
	if (isFinished_) 
	{
		return;
	}

	// 経過時間を1フレーム分進める
	counter_ += 1.5f / 60.0f;


	// 存続時間の上限に達したら
	if (counter_ >= kDuration)
	{
		counter_ = kDuration;
		// 終了扱いにする
		isFinished_ = true;
	}
	// Y軸方向の回転角度を設定する
	worldTransform_.rotation_.y = 3.14f;

	// 色変更オブジェクトに色の数値を設定する
	color_.w = std::clamp(1.0f - counter_ / kDuration, 0.0f, 1.0f);
	// 計算した色をオブジェクトに反映する
	objectColor_.SetColor(color_);
	// Z軸方向に回転させる
	worldTransform_.rotation_.z += 0.1f;
	// 時間経過に合わせてエフェクトを拡大する
	worldTransform_.scale_.x *= 1.05f;
	worldTransform_.scale_.y *= 1.07f;

	// ワールド変換行列を更新する
	worldTransform_.UpdateMatrix();
}
// エフェクトの描画処理
void Effect::Draw(KamataEngine::Camera& camera)
{
	// 設定した色を反映してエフェクトを描画する
	model_->Draw(worldTransform_, camera, &objectColor_);
}