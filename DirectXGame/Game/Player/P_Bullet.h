#pragma once
#include "KamataEngine.h"
#include "../Base/MyMath.h"

/// <summary>
/// プレイヤーが発射する通常弾を管理するクラス。
/// 弾の生成、移動、描画、速度、寿命などを管理する。
/// 敵との衝突判定を行い、衝突時の処理や消滅判定を行う。
/// </summary>

class Enemy;
class P_Bullet
{
public:

	#pragma region 基本構成
	/// <summary>
	/// プレイヤーの通常弾を初期化する。
	/// モデル、初期位置、移動速度を設定する。
	/// </summary>
	/// <param name="model">弾に使用するモデル</param>
	/// <param name="position">弾の初期位置</param>
	/// <param name="velocity">弾の移動速度</param>
	void Initialize(KamataEngine::Model* model, const KamataEngine::Vector3& position, const KamataEngine::Vector3& velocity);
	
	/// <summary>
	/// 通常弾の更新処理を行う。
	/// 移動や寿命のカウント、消滅判定を行う。
	/// </summary>
	void Update() ;
	
	/// <summary>
	/// 通常弾を描画する。
	/// </summary>
	/// <param name="camera">描画に使用するカメラ</param>
	void Draw(const KamataEngine::Camera& camera);

	#pragma endregion

	/// <summary>
	/// 弾のワールド変換情報を取得する。
	/// </summary>
	/// <returns>ワールド変換情報（読み取り専用）</returns>
	const KamataEngine::WorldTransform& GetWorldTransform() const { return worldTransform_; }
	
	#pragma region 状態

	/// <summary>
	/// 弾が死亡状態か判定する。
	/// </summary>
	/// <returns>死亡している場合はtrue、それ以外はfalse</returns>
	bool IsDead_PB() const { return isDead_pb_; }
	
	#pragma endregion

	#pragma region 衝突判定の準備

	// 当たり判定サイズ
	static inline const float kWidth = 0.8f;
	static inline const float kHeight = 0.8f;
	/// <summary>
	/// 弾のワールド座標を取得する。
	/// </summary>
	/// <returns>弾のワールド座標</returns>
	KamataEngine::Vector3 GetWorldPosition();

	#pragma endregion


	

	#pragma region 衝突判定 [ プレイヤーの弾  <<===>>  敵 ]
	
	/// <summary>
	/// 通常弾のAABBを取得する。
	/// </summary>
	/// <returns>弾の当たり判定領域</returns>
	AABB GetAABB();
	
	/// <summary>
	/// 敵との衝突時に通常弾側の衝突応答を行う。
	/// </summary>
	/// <param name="enemy">衝突した敵</param>
	void OnCollition(const Enemy* enemy);
	
	#pragma endregion


private:
	// モデル
	KamataEngine::Model* model_ = nullptr;

	// カメラ
	KamataEngine::Camera* camera_;
	
	// テクスチャハンドル
	uint32_t textureHandle_ = 0;
	
	KamataEngine::Vector3 velocity_ = {};
	// 速度
	KamataEngine::Vector3 PB_velocity_;

	KamataEngine::Model* model_P_Bullet_ = nullptr;
	// ワールド変換データ
	KamataEngine::WorldTransform worldTransform_;

	// 寿命
	static const int32_t kLifeTime = 30 * 5;
	// デスタイマー
	int32_t deathTimer_ = kLifeTime;
	// デスフラグ
	bool isDead_pb_ = false;

	

};
