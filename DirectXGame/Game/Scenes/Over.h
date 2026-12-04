#pragma once
#include "../Base/Fade.h"
#include "KamataEngine.h"
#include "BaseScene.h"
#include <cassert>
#include "../Base/MyMath.h"
#include "math.h"

/// <summary>
/// ゲームオーバー画面を管理するクラス。
/// プレイヤーがゲームオーバーになった際の画面表示を行う。
/// リトライやタイトル画面への遷移操作を管理し、
/// フェードイン・フェードアウトによる画面演出を行う。
/// </summary>

class Over : public BaseScene
{
public:

	/// <summary>
	/// ゲームオーバー画面が終了しているか判定する。
	/// </summary>
	/// <returns>終了している場合はtrue、それ以外はfalse</returns>
	bool IsFinishedO() const { return finishedO_; }
	
	/// <summary>
	/// リトライ要求があるか判定する。
	/// </summary>
	/// <returns>リトライ要求がある場合はtrue、それ以外はfalse</returns>
	bool IsFinishedO2() const { return finishedO_2; }

	/// <summary>
	/// ゲームオーバー画面を初期化する。
	/// カメラ、UI、フェードなどの設定を行う。
	/// </summary>
	void Initialize() override;
	
	/// <summary>
	/// ゲームオーバー画面の更新処理を行う。
	/// リトライやタイトルへの遷移操作、フェードを管理する。
	/// </summary>
	void Update() override;
	
	/// <summary>
	/// ゲームオーバー画面を描画する。
	/// ゲームオーバーの文字や操作案内などのUIを描画する。
	/// </summary>
	void Draw() override;

	/// <summary>
	/// ゲームオーバー画面のデストラクタ。
	/// 使用したスプライトやフェードなどのリソースを解放する。
	/// </summary>
	~Over();
	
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
	#pragma region UI

	uint32_t OverFontHandle_ = 0;
	KamataEngine::Sprite* OverFontSprite_ = nullptr;

	
	uint32_t UI_R_Handle_ = 0;
	KamataEngine::Sprite* UI_RSprite_ = nullptr;
	uint32_t UI_R_Handle_2 = 0;
	KamataEngine::Sprite* UI_RSprite_2 = nullptr;

	uint32_t UI_T_Handle_ = 0;
	KamataEngine::Sprite* UI_TSprite_ = nullptr;
	uint32_t UI_T_Handle_2 = 0;
	KamataEngine::Sprite* UI_TSprite_2 = nullptr;

	#pragma endregion

	// フェード
	Fade* fade_ = nullptr;
	// 現在のフェーズ
	Phase phase_ = Phase::kFadeIn;

	uint32_t Botan_ = 0;

	bool finishedO_ = false;
	bool finishedO_2 = false;
};