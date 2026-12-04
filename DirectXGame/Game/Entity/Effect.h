#pragma once
#include "KamataEngine.h"

/// <summary>
/// エフェクトを管理するクラス。
/// モデルの生成、位置、回転、サイズ、色などを設定し、
/// 時間経過によるエフェクトの更新と描画を行う。
/// また、経過時間によってエフェクトの終了を判定する。
/// </summary>

class Effect
{
public:

	/// <summary>
	/// エフェクトを初期化する。
	/// モデル、回転、サイズ、位置、色を設定する。
	/// </summary>
	/// <param name="model">エフェクトに使用するモデル</param>
	/// <param name="rotate">回転角度</param>
	/// <param name="size">エフェクトの大きさ</param>
	/// <param name="position">エフェクトの発生位置</param>
	/// <param name="color">エフェクトの色</param>
	void Initialize(KamataEngine::Model* model, float rotate, float size, KamataEngine::Vector3 position, KamataEngine::Vector3 color);

	/// <summary>
	/// エフェクトの状態を更新する。
	/// 経過時間を管理し、終了判定を行う。
	/// </summary>
	void Update();

	/// <summary>
	/// エフェクトを描画する。
	/// </summary>
	/// <param name="camera">描画に使用するカメラ</param>
	void Draw(KamataEngine::Camera& camera);

	/// <summary>
	/// エフェクトが終了しているか判定する。
	/// </summary>
	/// <returns>終了している場合はtrue、継続中の場合はfalse</returns>
	bool IsFinished() const { return isFinished_; }

private:
	// 存続時間
	const float kDuration = 1.0f;

	// 経過時間
	float counter_ = 0.0f;

	// 終了フラグ
	bool isFinished_ = false;

	// モデル
	KamataEngine::Model* model_ = nullptr;

	// ワールド変換
	KamataEngine::WorldTransform worldTransform_;

	// 色変更
	KamataEngine::ObjectColor objectColor_;

	// RGBAカラー
	KamataEngine::Vector4 color_ = {1, 1, 1, 1};
};
