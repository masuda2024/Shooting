#pragma once
#include"KamataEngine.h"
#include"../Base/MyMath.h"
#include<array>
#define _USE_MATH_DEFINES
#include<math.h>

/// <summary>
/// プレイヤーの範囲攻撃を管理するクラス。
/// 複数のパーティクルを円形に配置し、
/// 一定時間、周囲に広がる範囲攻撃の演出を行う。
/// 攻撃の移動、描画、色の変化、存続時間を管理し、
/// 敵との衝突判定や消滅処理を行う。
/// </summary>

class Enemy;
class AllRound
{
public:

	/// <summary>
	/// 範囲攻撃を初期化する。
	/// モデルと発生位置を設定し、パーティクルの配置を行う。
	/// </summary>
	/// <param name="model">範囲攻撃に使用するモデル</param>
	/// <param name="position">範囲攻撃の発生位置</param>
	void Initialize(KamataEngine::Model* model,  KamataEngine::Vector3 position);

	/// <summary>
	/// 範囲攻撃の更新処理を行う。
	/// パーティクルの移動、色の変化、経過時間の管理を行う。
	/// </summary>
	void Update();

	/// <summary>
	/// 範囲攻撃を描画する。
	/// </summary>
	/// <param name="camera">描画に使用するカメラ</param>
	void Draw(const KamataEngine::Camera& camera);

	/// <summary>
	/// 範囲攻撃が死亡状態か判定する。
	/// </summary>
	/// <returns>死亡している場合はtrue、それ以外はfalse</returns>
	bool IsDead_AR() const { return isDead_ar_; }
	
	#pragma region 衝突判定の準備

	// 当たり判定サイズ
	static inline const float kWidth = 0.8f;
	static inline const float kHeight = 0.8f;
	/// <summary>
	/// 範囲攻撃のワールド座標を取得する。
	/// </summary>
	/// <returns>範囲攻撃のワールド座標</returns>
	KamataEngine::Vector3 GetWorldPosition();

    #pragma endregion


	#pragma region 衝突判定 [ プレイヤーの範囲攻撃  <<===>>  敵 ]

	/// <summary>
	/// 指定したパーティクルのAABBを取得する。
	/// </summary>
	/// <param name="index">当たり判定を取得するパーティクルの番号</param>
	/// <returns>指定したパーティクルのAABB</returns>
	AABB GetAABB(int index);

	/// <summary>
	/// 敵との衝突時に範囲攻撃側の衝突応答を行う。
	/// </summary>
	/// <param name="enemy">衝突した敵</param>
	void OnCollition2(const Enemy* enemy);
	
    #pragma endregion


	

	
	


private:
	// ワールド変換データ
	KamataEngine::WorldTransform worldTransform_;

	// カメラ
	KamataEngine::Camera* camera_;

	// モデル
	KamataEngine::Model* model_;
	KamataEngine::Model* model_AllRound_ = nullptr;


	// パーティクルの個数
	static inline const uint32_t kNumParticles = 16;
	std::array<KamataEngine::WorldTransform, kNumParticles> WorldTransforms_;
	// 存続時間
	static inline const float kDuration = 10.0f;

	// 移動の速さ
	static inline const float kSpeed = 1.0f;

	// 分割した1個分の角度
	static inline const float kAngleUnit = 2 * float(M_PI) / kNumParticles;
	
	// デスフラグ
	bool isDead_ar_ = false;

	// 終了フラグ
	bool isFinished_ = false;
	
	// 経過時間カウント
	float counter_ = 0.0f;

	// 色変更オブジェクト
	KamataEngine::ObjectColor objectColor_;
	
	// 色の数値
	KamataEngine::Vector4 color_;
};
