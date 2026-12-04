#pragma once
#include"kamataEngine.h"
#include "../Base/Fade.h"
#include "BaseScene.h"

/// <summary>
/// チュートリアル画面を管理するクラス。
/// 操作方法やゲームの説明を複数のページに分けて表示する。
/// ページの切り替えやスキップ、ゲーム開始の操作を管理し、
/// フェード演出を行って次のシーンへ遷移する。
/// </summary>

class Tutorial : public BaseScene
{
public:
	enum class Phase
	{
		kFadeIn,  // フェードイン
		kMain,    // メイン部
		kFadeOut, // フェードアウト
	};

	/// <summary>
	/// チュートリアル画面が終了しているか判定する。
	/// </summary>
	/// <returns>終了している場合はtrue、それ以外はfalse</returns>
	bool IsFinishedTU() const { return finishedTU_; }

	/// <summary>
	/// チュートリアル画面を初期化する。
	/// モデル、カメラ、UI、フェードなどの設定を行う。
	/// </summary>
	void Initialize() override;
	
	/// <summary>
	/// チュートリアル画面の更新処理を行う。
	/// ページ切り替え、スキップ、フェード、シーン遷移を管理する。
	/// </summary>
	void Update() override;
	
	/// <summary>
	/// チュートリアル画面を描画する。
	/// 3Dモデルや各ページのUIを描画する。
	/// </summary>
	void Draw() override;

	/// <summary>
	/// チュートリアル画面のデストラクタ。
	/// 使用したスプライトやフェードなどのリソースを解放する。
	/// </summary>
	~Tutorial();
	
	
private:
	
	// 3Dモデルデータ
	KamataEngine::Model* model_ = nullptr;
	
	// カメラ
	KamataEngine::Camera camera_;
	
	// ワールドトランスフォーム
	KamataEngine::WorldTransform worldTransform_;
	KamataEngine::WorldTransform worldTransformPlayer_;
	std::vector<std::vector<KamataEngine::WorldTransform*>> worldTransformBlocks_; // stdでエラーが起きたらKamataEngine::をいれる

	// 終了フラグ
	bool finishedTU_ = false;

	// フェード
	Fade* fade_ = nullptr;
	
	// 現在のフェーズ
	Phase phase_ = Phase::kFadeIn;
	
	// テクスチャハンドル
	uint32_t textureHandle_ = 0;

	KamataEngine::Vector2 tutorialPos_ = {0, 0};
	KamataEngine::Vector2 tutorialPos_2 = {0, 0};
	KamataEngine::Vector2 tutorialPos_3 = {0, 0};

	enum class Pages
	{
		p1,
		p2,
	};
	Pages page_ = Pages ::p1;


	/**/
	
	// Skip
	uint32_t Skip_Handle_ = 0;
	KamataEngine::Sprite* Skip_Sprite_ = nullptr;

	uint32_t Skip_Handle_2 = 0;
	KamataEngine::Sprite* Skip_Sprite_2 = nullptr;

	// Start
	uint32_t Start_Handle_ = 0;
	KamataEngine::Sprite* Start_Sprite_ = nullptr;

	uint32_t Start_Handle_2 = 0;
	KamataEngine::Sprite* Start_Sprite_2 = nullptr;

	// Left
	uint32_t Left_Handle_ = 0;
	KamataEngine::Sprite* Left_Sprite_ = nullptr;

	uint32_t Left_Handle_2 = 0;
	KamataEngine::Sprite* Left_Sprite_2 = nullptr;

	// Right
	uint32_t Right_Handle_ = 0;
	KamataEngine::Sprite* Right_Sprite_ = nullptr;

	uint32_t Right_Handle_2 = 0;
	KamataEngine::Sprite* Right_Sprite_2 = nullptr;
	
	
	bool UI_01 = false;
	uint32_t UI_01_Handle_ = 0;
	KamataEngine::Sprite* UI_01_Sprite_ = nullptr;


	// 1ページ
	uint32_t t_Handle_ = 0;
	KamataEngine::Sprite* tutorialSprite_ = nullptr;
	
	// 2ページ
	uint32_t t_Handle2_ = 0;
	KamataEngine::Sprite* tutorialSprite2_ = nullptr;
	
	
	uint32_t Botan_ = 0;
};
