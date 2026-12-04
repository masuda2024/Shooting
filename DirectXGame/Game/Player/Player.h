#pragma once
#include "KamataEngine.h"
#include "P_Bullet.h"
#include "AllRound.h"
#include <numbers>
#include <list>

#include "PlayerNormalState.h"
#include "PlayerAllRoundState.h"
#include <memory>

/// <summary>
/// プレイヤーを管理するクラス。
/// プレイヤーの移動、攻撃、描画、座標情報などを管理する。
/// 通常弾による攻撃と範囲攻撃の2種類の攻撃方法を持ち、
/// 生成した弾や範囲攻撃の更新・管理を行う。
/// また、ステートパターンを利用して通常状態と範囲攻撃状態を切り替え、
/// プレイヤーの行動を管理する。
/// </summary>

class Player 
{
public:

	/// <summary>
	/// プレイヤーを初期化する。
	/// モデル、カメラ、初期位置などを設定する。
	/// </summary>
	/// <param name="model">プレイヤーに使用するモデル</param>
	/// <param name="camera">描画に使用するカメラ</param>
	/// <param name="position">プレイヤーの初期位置</param>
	void Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, KamataEngine::Vector3& position);

	/// <summary>
	/// プレイヤーの更新処理を行う。
	/// 移動、攻撃、弾の管理、現在の状態に応じた処理を行う。
	/// </summary>
	void Update();

	/// <summary>
	/// プレイヤーの移動処理を行う。
	/// 入力に応じて移動方向や位置を更新する。
	/// </summary>
	void Move();

	/// <summary>
	/// プレイヤーと所有する攻撃オブジェクトを描画する。
	/// </summary>
	void Draw();

	/// <summary>
	/// プレイヤーのデストラクタ。
	/// 生成した弾や範囲攻撃などのリソースを解放する。
	/// </summary>
	~Player();

	/// <summary>
	/// プレイヤーのワールド座標を取得する。
	/// </summary>
	/// <returns>プレイヤーのワールド座標</returns>
	KamataEngine::Vector3 GetWorldPosition();

	/// <summary>
	/// プレイヤーの通常弾による攻撃処理を行う。
	/// 発射間隔を管理し、通常弾を生成する。
	/// </summary>
	void Attack();

	/// <summary>
	/// プレイヤーの範囲攻撃処理を行う。
	/// 範囲攻撃オブジェクトを生成して攻撃を行う。
	/// </summary>
	void Attack2();

	/// <summary>
	/// プレイヤーの状態を変更する。
	/// 新しい状態を設定し、状態の初期化を行う。
	/// </summary>
	/// <param name="newState">変更先のプレイヤー状態</param>
	void ChangeState(std::unique_ptr<PlayerState> newState);

	/// <summary>
	/// 範囲攻撃の発動要求を設定する。
	/// </summary>
	void RequestAllRound();
	
	/// <summary>
	/// 範囲攻撃の発動要求を取得し、要求フラグを消費する。
	/// </summary>
	/// <returns>発動要求がある場合はtrue、ない場合はfalse</returns>
	bool ConsumeAllRoundRequest();

	/// <summary>
	/// プレイヤーが所有する通常弾のリストを取得する。
	/// </summary>
	/// <returns>通常弾のリスト（読み取り専用）</returns>
	const std::list<P_Bullet*>& GetBullets() const { return p_bullets_; }

	/// <summary>
	/// プレイヤーが所有する範囲攻撃のリストを取得する。
	/// </summary>
	/// <returns>範囲攻撃のリスト（読み取り専用）</returns>
	const std::list<AllRound*>& GetRound() const { return allRounds_; }

	// 当たり判定サイズ
	static inline const float kWidth = 1.5f;
	static inline const float kHeight = 1.0f;

private:
	// モデル
	KamataEngine::Model* model_ = nullptr;

	// カメラ
	KamataEngine::Camera* camera_ = nullptr;

	// ワールド変換データ
	KamataEngine::WorldTransform worldTransform_;

	// 3Dレティクル用ワールド変換
	KamataEngine::WorldTransform worldTransform3DReticle_;

	// キーボード入力
	KamataEngine::Input* input_ = nullptr;

	// カーソルモデル
	KamataEngine::Model* modelCursor_ = nullptr;

	// テクスチャ
	uint32_t textureHandle_ = 0;

	#pragma region 弾
	// 通常弾
	std::list<P_Bullet*> p_bullets_;

	// 範囲攻撃
	std::list<AllRound*> allRounds_;

	#pragma endregion

	// 発射タイマー
	int32_t fireTimer_ = 0;

	// 発射間隔
	static const int kFireInterval = 30;

	// 現在の状態
	std::unique_ptr<PlayerState> state_;

	// 範囲攻撃の発動要求フラグ
	bool allRoundRequested_ = false;
};
