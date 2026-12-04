#pragma once
#include "KamataEngine.h"


#include "../Base/MyMath.h"
#include <list>
#include "../Base/Fade.h"



#include "../Entity/Effect.h"



#include "../Entity/Stage.h"

#include "../Player/Player.h"
#include "../UI/GraphBar.h"
#include "../UI/SkillBar.h"


#include "../Enemy/Enemy.h"


#include"../UI/DrawNumber.h"

#include "BaseScene.h"

/// <summary>
/// ゲーム本編を管理するクラス。
/// プレイヤー、敵、ステージ、制限時間、スキル、スコアなどの
/// ゲームに必要な要素を管理する。
/// プレイヤーと敵の更新処理や衝突判定、エフェクトの生成・更新・描画を行う。
/// また、ポーズ、プレイヤーの死亡、敵の全滅によるゲームクリアなどの
/// ゲーム進行をフェーズによって管理し、各シーンへの遷移を行う。
/// </summary>

class Game : public BaseScene
{
public:

	/// <summary>
	/// ゲーム本編を初期化する。
	/// プレイヤー、敵、ステージ、UI、エフェクトなどを生成する。
	/// </summary>
	void Initialize() override;
	
	/// <summary>
	/// ゲーム本編の更新処理を行う。
	/// 各オブジェクトの更新、衝突判定、スコア管理、
	/// フェーズ管理などを行う。
	/// </summary>
	void Update() override;
	
	/// <summary>
	/// ゲーム本編を描画する。
	/// 背景、3Dモデル、UI、エフェクトなどを描画する。
	/// </summary>
	void Draw() override;
	
	/// <summary>
	/// ゲームクラスのデストラクタ。
	/// 生成したプレイヤー、敵、エフェクトなどのリソースを解放する。
	/// </summary>
	~Game();

	#pragma region ゲームの状態管理

	/// <summary>
	/// プレイヤーがゲームオーバー状態になったか判定する。
	/// </summary>
	/// <returns>ゲームオーバーの場合はtrue、それ以外はfalse</returns>
	bool IsFinishedGAME() const { return finishedGAME_; } // ゲームオーバー

	/// <summary>
	/// 敵を全滅させてゲームクリア状態になったか判定する。
	/// </summary>
	/// <returns>ゲームクリアの場合はtrue、それ以外はfalse</returns>
	bool IsFinishedGAME2() const { return finishedGAME2_; } ////ゲームクリア

	/// <summary>
	/// タイトル画面へ戻る要求があるか判定する。
	/// </summary>
	/// <returns>タイトルへ戻る場合はtrue、それ以外はfalse</returns>
	bool IsFinishedGAME3() const { return finishedGAME3_; } ////ゲームクリア


	#pragma endregion
	
	/// <summary>
	/// 指定した位置にエフェクトを生成する。
	/// </summary>
	/// <param name="position">エフェクトの発生位置</param>
	void EffectBorn(KamataEngine::Vector3 position);

	/// <summary>
	/// プレイヤー、通常弾、範囲攻撃、敵の衝突判定を行う。
	/// 衝突したオブジェクトに応じて衝突応答を実行する。
	/// </summary>
	void CheckAllCollisions();

	/// <summary>
	/// 現在のゲームスコアを取得する。
	/// </summary>
	/// <returns>現在のスコア</returns>
	uint32_t GetScore() const;

private:
	
	
	// ワールドトランスフォーム
	KamataEngine::WorldTransform worldTransform_;
	
	// テクスチャハンドル
	uint32_t textureHandle_ = 0;
	
	// カメラ
	KamataEngine::Camera camera_;
	KamataEngine::DebugCamera* debugCamera_ = nullptr;
	
	//デバッグカメラ
	bool isDebugCameraActive_ = false;
	
	// テクスチャハンドル
	uint32_t textureHandleStage_ = 0;
	
	// クラス
	Stage* stage_ = nullptr;
	
	bool gameActive = true;
	bool finishedGAME_ = false;
	bool finishedGAME2_ = false;
	bool finishedGAME3_ = false;


	#pragma region エフェクト

	KamataEngine::Model* modelEffect_ = nullptr;
	// エフェクト一覧
	std::list<Effect*> effects_;

	uint32_t OFF_Effect = true;
	uint32_t ON_Effect = false;

	// エフェクト発生の間隔（例: 30フレームに1回 = 約0.5秒に1回）
	const int kEffectInterval = 60;
	// 発射タイマー
	int effectTimer_ = 0;


	#pragma endregion

	


	// 制限時間
	GraphBar* graphBar_ = nullptr;
	uint32_t textureHandleGraph_ = 0;
	float time_ = 1280.0f;
	

	// スキル
	SkillBar* skillBar_ = nullptr;
	float skill_ = 0.0f;
	float MaxSkill_ = 1280.0f;
	bool skillActive_ = false;
	bool c_skillUp = true;


	#pragma region プレイヤー


	Player* player_ = nullptr;
	// 3Dモデル
	KamataEngine::Model* modelPlayer_ = nullptr;


	#pragma endregion

	

	#pragma region 敵

	//Enemy* enemy_ = nullptr;
	std::list<Enemy*> enemies_;
	// 3Dモデル
	KamataEngine::Model* modelEnemy_ = nullptr;
	//敵の数
	int32_t enemyCount = 10;
    
	#pragma endregion










	// スコア
	uint32_t textureHandleNumber_ = 0;
	DrawNumber* drawNumber_ = nullptr;
	int gameScore_ = 0;
	

    
	#pragma region UI・ポーズ画面

	// ESC
	uint32_t ESC_Handle_ = 0;
	KamataEngine::Sprite* ESC_Sprite_ = nullptr;

	// ESC
	uint32_t ESC_Handle_2 = 0;
	KamataEngine::Sprite* ESC_Sprite_2 = nullptr;

	// ポーズ画面時のUI
	uint32_t PoseUI_Handle_ = 0;
	KamataEngine::Sprite* PoseUI_Sprite_ = nullptr;

	uint32_t PoseUI_Handle_2 = 0;
	KamataEngine::Sprite* PoseUI_Sprite_2 = nullptr;

	uint32_t PoseUI2_Handle_ = 0;
	KamataEngine::Sprite* PoseUI2_Sprite_ = nullptr;

	uint32_t PoseUI2_Handle_2 = 0;
	KamataEngine::Sprite* PoseUI2_Sprite_2 = nullptr;





	#pragma endregion

	#pragma region 効果音

	uint32_t explosion_ = 0;
	uint32_t cannon_ = 0;

	#pragma endregion

	#pragma region フェーズ・フェード

	// ゲームのフェーズ(型)
	enum class Phase 
	{
		kFadeIn, // フェードイン
		kPlay,   // ゲームプレイ
		kPose,
		kDeath,      // プレイヤーのデス演出
		kEnemyDeath, // 敵のデス演出
		kFadeOut,    // フェードアウト(オーバー)
		kFadeOut2,   // フェードアウト(クリア)
		kFadeOut3,   // フェードアウト(タイトルに戻る)
	};

	// ゲームの現在フェーズから開始
	Phase phase_;

	// フェーズの切り替え
	// void ChangePhase();

	// フェード
	Fade* fade_ = nullptr;
	#pragma endregion







	#pragma region 初期化処理
	/// <summary>
	/// フェード機能を初期化する。
	/// </summary>
	void InitializeFade();
	
	/// <summary>
	/// ステージを初期化する。
	/// 背景モデルやテクスチャなどを設定する。
	/// </summary>
	void InitializeStage();
	
	/// <summary>
	/// プレイヤーを初期化する。
	/// プレイヤーのモデルや初期位置などを設定する。
	/// </summary>
	void InitializePlayer();
	
	/// <summary>
	/// 敵キャラクターを初期化する。
	/// 敵のモデルや配置、生成数などを設定する。
	/// </summary>
	void InitializeEnemies();
	
	/// <summary>
	/// ゲーム画面のUIを初期化する。
	/// 制限時間、スキルゲージ、スコア、ポーズ画面などを設定する。
	/// </summary>
	void InitializeUI();
	
	/// <summary>
	/// エフェクトを初期化する。
	/// エフェクトに使用するモデルなどを設定する。
	/// </summary>
	void InitializeEffect();
	
	/// <summary>
	/// ゲーム内で使用する効果音を初期化する。
	/// </summary>
	void InitializeSound();

	#pragma endregion

	#pragma region 更新処理

	/// <summary>
	/// カメラの更新処理を行う。
	/// 通常カメラとデバッグカメラの切り替えなどを管理する。
	/// </summary>
	void UpdateCamera();
	
	/// <summary>
	/// ステージの更新処理を行う。
	/// </summary>
	void UpdateStage();
	
	/// <summary>
	/// プレイヤーの更新処理を行う。
	/// 移動や攻撃などのプレイヤーの行動を管理する。
	/// </summary>
	void UpdatePlayer();
	
	/// <summary>
	/// スキルゲージの更新処理を行う。
	/// スキルの増加や発動状態を管理する。
	/// </summary>
	void UpdateSkill();
	
	/// <summary>
	/// 敵キャラクターの更新処理を行う。
	/// 敵の移動や状態、死亡判定などを管理する。
	/// </summary>
	void UpdateEnemies();
	
	/// <summary>
	/// スコアの更新処理を行う。
	/// 敵を倒した際などのスコア加算を管理する。
	/// </summary>
	void UpdateScore();
	
	/// <summary>
	/// エフェクトの更新処理を行う。
	/// エフェクトの時間経過や終了判定を管理する。
	/// </summary>
	void UpdateEffects();

	#pragma endregion

	#pragma region フェーズ管理

	/// <summary>
	/// 現在のゲームフェーズに応じた更新処理を実行する。
	/// </summary>
	void UpdatePhase();
	
	/// <summary>
	/// 通常のゲームプレイ中の更新処理を行う。
	/// プレイヤーや敵の行動、ゲーム進行を管理する。
	/// </summary>
	void UpdatePlay();
	
	/// <summary>
	/// ポーズ中の更新処理を行う。
	/// ゲームの一時停止や再開などを管理する。
	/// </summary>
	void UpdatePose();
	
	/// <summary>
	/// プレイヤー死亡時の更新処理を行う。
	/// 死亡演出やゲームオーバーへの遷移を管理する。
	/// </summary>
	void UpdateDeath();
	
	/// <summary>
	/// 敵全滅時の更新処理を行う。
	/// クリア演出やゲームクリアへの遷移を管理する。
	/// </summary>
	void UpdateEnemyDeath();
	
	/// <summary>
	/// ゲーム開始時のフェードイン処理を行う。
	/// </summary>
	void UpdateFadeIn();
	
	/// <summary>
	/// ゲームオーバー時のフェードアウト処理を行う。
	/// </summary>
	void UpdateFadeOut();
	
	/// <summary>
	/// ゲームクリア時のフェードアウト処理を行う。
	/// </summary>
	void UpdateFadeOut2();
	
	/// <summary>
	/// タイトル画面へ戻る際のフェードアウト処理を行う。
	/// </summary>
	void UpdateFadeOut3();

	#pragma endregion

	#pragma region 描画処理

	/// <summary>
	/// ゲーム画面の背景を描画する。
	/// </summary>
	void DrawBackground();
	
	/// <summary>
	/// ゲーム内の3Dモデルを描画する。
	/// プレイヤー、敵、ステージなどを描画する。
	/// </summary>
	void DrawModel();
	
	/// <summary>
	/// ゲーム画面のUIを描画する。
	/// スコア、制限時間、スキルゲージなどを描画する。
	/// </summary>
	void DrawUI();
	
	/// <summary>
	/// ポーズ画面専用のUIを描画する。
	/// </summary>
	void DrawPauseUI();

	#pragma endregion


};
