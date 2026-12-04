#pragma once
#include"kamataEngine.h"
#include "../Base/Fade.h"
#include "BaseScene.h"

/// <summary>
/// タイトル画面を管理するクラス。
/// タイトルロゴ、スタートボタン、クレジットなどのUIを表示する。
/// フェードイン・フェードアウトや画面内の演出を管理し、
/// チュートリアル画面やゲーム終了への遷移を行う。
/// </summary>


class Title : public BaseScene
{
public:
	enum class Phase 
	{
		kFadeIn,  // フェードイン
		kMain,    // メイン部
		kPose,    // ポーズ
		kFadeOut, // フェードアウト
	};

	/// <summary>
	/// タイトル画面を初期化する。
	/// カメラ、タイトルロゴ、UI、フェードなどの設定を行う。
	/// </summary>
	void Initialize() override;
	
	/// <summary>
	/// タイトル画面の更新処理を行う。
	/// スタート操作、クレジット表示、UI演出、フェードを管理する。
	/// </summary>
	void Update() override;
	
	/// <summary>
	/// タイトル画面を描画する。
	/// タイトルロゴやスタートボタンなどのUIを描画する。
	/// </summary>
	void Draw() override;
	
	/// <summary>
	/// タイトル画面のデストラクタ。
	/// 使用したスプライトやフェードなどのリソースを解放する。
	/// </summary>
	~Title();
	
	/// <summary>
	/// タイトル画面が終了しているか判定する。
	/// </summary>
	/// <returns>終了している場合はtrue、それ以外はfalse</returns>
	bool IsFinishedT() const { return finishedTitle_; }
	
	/// <summary>
	/// ゲーム全体の終了要求があるか判定する。
	/// </summary>
	/// <returns>ゲーム終了要求がある場合はtrue、それ以外はfalse</returns>
	bool IsFinishedGame() const { return finishedGame_; }


private:
	// カメラ
	KamataEngine::Camera camera_;
	
	// ワールドトランスフォーム
	KamataEngine::WorldTransform worldTransform_;
	
	// void ChangeScene();
	std::vector<std::vector<KamataEngine::WorldTransform*>> worldTransformBlocks_; // stdでエラーが起きたらKamataEngine::をいれる

	// テクスチャハンドル
	uint32_t textureHandle_ = 0;
	
	// スプライト
	KamataEngine::Sprite* titleSprite_ = nullptr;


	uint32_t CreditsHandle_ = 0;
	KamataEngine::Sprite* CreditsSprite_ = nullptr;



	uint32_t Title_Text_H_ = 0;
	KamataEngine::Sprite* Title_Text_S_ = nullptr;
	bool t_texMove = true;



	uint32_t T_StartHandle_ = 0;
	KamataEngine::Sprite* T_StartSprite_ = nullptr;
	uint32_t T_StartHandle_2 = 0;
	KamataEngine::Sprite* T_StartSprite_2 = nullptr;
	int blinkTimer_ = 0; // 点滅用のフレームカウンター






	#pragma region UI


	uint32_t Back_H = 0;
	KamataEngine::Sprite* Back_S = nullptr;


	uint32_t Finish_ = 0;
	KamataEngine::Sprite* Finish_S_ = nullptr;
	

	uint32_t Finish_A = 0;
	KamataEngine::Sprite* Finish_S_A = nullptr;
	

	uint32_t Finish_B = 0;
	KamataEngine::Sprite* Finish_S_B = nullptr;
	
	uint32_t Finish_C = 0;
	KamataEngine::Sprite* Finish_S_C = nullptr;


	#pragma endregion



	bool finishedTitle_ = false;
	bool finishedGame_ = false;


	// フェード
	Fade* fade_ = nullptr;
	// 現在のフェーズ
	Phase phase_ = Phase::kFadeIn;

	uint32_t Botan_ = 0;
};
