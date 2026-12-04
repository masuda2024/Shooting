#pragma once
#include "KamataEngine.h"

#include <numbers>
#include "../Base/MyMath.h"

/// <summary>
/// 敵キャラクターを管理するクラス。
/// 敵の生成、位置情報、更新、描画などを管理する。
/// プレイヤーの通常弾や範囲攻撃との衝突判定を行い、
/// 被弾時の処理や死亡状態、一定時間経過後の復活処理を管理する。
/// </summary>

class P_Bullet;
class AllRound;
class Enemy 
{
public:
	
	/// <summary>
	/// 敵キャラクターを初期化する。
	/// モデル、カメラ、初期位置を設定する。
	/// </summary>
	/// <param name="model">敵に使用するモデル</param>
	/// <param name="camera">描画に使用するカメラ</param>
	/// <param name="position">敵の初期位置</param>
	void Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, KamataEngine::Vector3& position);
	
	/// <summary>
	/// 敵キャラクターの状態を更新する。
	/// 移動、死亡状態、復活タイマーなどを管理する。
	/// </summary>
	void Update();
	
	/// <summary>
	/// 敵キャラクターを描画する。
	/// </summary>
	void Draw();
	
	/// <summary>
	/// 敵キャラクターのデストラクタ。
	/// </summary>
	~Enemy();
	
	/// <summary>
	/// 敵キャラクターのワールド座標を取得する。
	/// </summary>
	/// <returns>ワールド座標</returns>
	KamataEngine::Vector3 GetWorldPosition();
	const KamataEngine::Vector3& GetPosition() const { return worldTransform_.translation_; }

	static inline const float kWidth = 3.0f;
	static inline const float kHeight = 4.0f;




	#pragma region 衝突判定 [ プレイヤーの弾  <<===>>  敵 ]

	/// <summary>
	/// 敵キャラクターのAABBを取得する。
	/// </summary>
	/// <returns>敵の当たり判定領域</returns>
	AABB GetAABB();
	
	/// <summary>
	/// プレイヤーの通常弾と敵の衝突時の処理を行う。
	/// </summary>
	/// <param name="playerBullet">衝突したプレイヤーの弾</param>
	void OnCollition(const P_Bullet* playerBullet);

	#pragma endregion

	#pragma region 衝突判定 [ プレイヤーの弾  <<===>>  敵 ]

	// 衝突応答
	void OnCollition2(const AllRound* allRound);

    #pragma endregion

	/// <summary>
	/// 敵が死亡しているか判定する。
	/// </summary>
	/// <returns>死亡している場合はtrue、生存している場合はfalse</returns>
	bool IsE_Dead() const { return E_Dead_; }


private:

	// モデル
	KamataEngine::Model* model_ = nullptr;
	// カメラ
	KamataEngine::Camera* camera_;
	// ワールド変換データ
	KamataEngine::WorldTransform worldTransform_;
	
	uint32_t respawnTimer = 120;
	
	bool E_Dead_ = false;
};
