#pragma once
#include "../Base/Fade.h"
#include "KamataEngine.h"
#include "../UI/ClearNumber.h"
#include "BaseScene.h"
#include <cassert>
#include "../Base/MyMath.h"
#include "math.h"

/// <summary>
/// ゲームクリア画面を管理するクラス。
/// ゲームクリアの文字や獲得したスコアを表示する。
/// リトライやタイトル画面への遷移操作を管理し、
/// フェードイン・フェードアウトによる画面演出を行う。
/// </summary>

class Clear : public BaseScene
{
public:
	
	/// <summary>
	/// ゲームクリア画面が終了しているか判定する。
	/// </summary>
	/// <returns>終了している場合はtrue、それ以外はfalse</returns>
	bool IsFinishedC() const { return finishedC_; }

	/// <summary>
	/// リトライ要求があるか判定する。
	/// </summary>
	/// <returns>リトライ要求がある場合はtrue、それ以外はfalse</returns>
	bool IsFinishedC2() const { return finishedC_2; }

	/// <summary>
	/// ゲームクリア画面を初期化する。
	/// カメラ、UI、スコア表示、フェードなどの設定を行う。
	/// </summary>
	void Initialize() override;
	
	/// <summary>
	/// ゲームクリア画面の更新処理を行う。
	/// リトライやタイトルへの遷移操作、フェードを管理する。
	/// </summary>
	void Update() override;
	
	/// <summary>
	/// ゲームクリア画面を描画する。
	/// クリア表示や獲得スコア、操作案内などを描画する。
	/// </summary>
	void Draw() override;

	/// <summary>
	/// ゲームクリア画面のデストラクタ。
	/// 使用したスプライトやフェードなどのリソースを解放する。
	/// </summary>
	~Clear();
	
	/// <summary>
	/// ゲーム中に獲得したスコアを設定する。
	/// </summary>
	/// <param name="score">設定するスコア</param>
	void SetScore(uint32_t score);

private:
	
	// 3Dモデルデータ
	KamataEngine::Model* model_ = nullptr;
	
	// カメラ
	KamataEngine::Camera camera_;
	
	// ワールドトランスフォーム
	KamataEngine::WorldTransform worldTransform_;
	std::vector<std::vector<KamataEngine::WorldTransform*>> worldTransformBlocks_; // stdでエラーが起きたらKamataEngine::をいれる

	enum class Phase 
	{
		kFadeIn,  // フェードイン
		kMain,    // メイン部
		kFadeOut, // フェードアウト
	};

	// テクスチャハンドル
	uint32_t textureHandle_ = 0;

	uint32_t Back_H = 0;
	KamataEngine::Sprite* Back_S = nullptr;



	#pragma region UI
	uint32_t ClearFontHandle_ = 0;
	KamataEngine::Sprite* ClearFontSprite_ = nullptr;

	
	uint32_t UI_R_Handle_ = 0;
	KamataEngine::Sprite* UI_RSprite_ = nullptr;
	uint32_t UI_R_Handle_2 = 0;
	KamataEngine::Sprite* UI_RSprite_2 = nullptr;

	uint32_t UI_T_Handle_ = 0;
	KamataEngine::Sprite* UI_TSprite_ = nullptr;
	uint32_t UI_T_Handle_2 = 0;
	KamataEngine::Sprite* UI_TSprite_2 = nullptr;
	
	#pragma endregion



	// スコア
	uint32_t textureHandleNumber_ = 0;
	KamataEngine::Sprite* Number_S_ = nullptr;
	ClearNumber* clearNumber_ = nullptr;
	uint32_t score_ = 0;
	
	// 終了フラグ
	bool finishedC_ = false;
	bool finishedC_2 = false;

	// フェード
	Fade* fade_ = nullptr;
	
	// 現在のフェーズ
	Phase phase_ = Phase::kFadeIn;

	uint32_t Botan_ = 0;
};
