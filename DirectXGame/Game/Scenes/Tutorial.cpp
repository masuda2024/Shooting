#include "Tutorial.h"
using namespace KamataEngine;
// 初期化
void Tutorial::Initialize()
{

#pragma region UI
	
	// スキップボタンの通常画像を読み込み、スプライトを生成
	Skip_Handle_ = TextureManager::Load("UI/Skip.png");
	Skip_Sprite_ = KamataEngine::Sprite::Create(Skip_Handle_, {576, 656});

	// スキップボタンを押したときの画像を読み込み、スプライトを生成
	Skip_Handle_2 = TextureManager::Load("UI/Pushed_Skip.png");
	Skip_Sprite_2 = KamataEngine::Sprite::Create(Skip_Handle_2, {576, 656});
	

	// スタートボタンの通常画像を読み込み、スプライトを生成
	Start_Handle_ = TextureManager::Load("UI/Start.png");
	Start_Sprite_ = KamataEngine::Sprite::Create(Start_Handle_, {576, 656});
	
	// スタートボタンを押したときの画像を読み込み、スプライトを生成
	Start_Handle_2 = TextureManager::Load("UI/Pushed_Start.png");
	Start_Sprite_2 = KamataEngine::Sprite::Create(Start_Handle_2, {576, 656});
	

	// 左矢印の通常画像を読み込み、スプライトを生成
	Left_Handle_ = TextureManager::Load("UI/Left_Arrow_A.png");
	Left_Sprite_ = KamataEngine::Sprite::Create(Left_Handle_, {412, 656});
	
	// 左矢印を押したときの画像を読み込み、スプライトを生成
	Left_Handle_2 = TextureManager::Load("UI/Pushed_Left_Arrow_A.png");
	Left_Sprite_2 = KamataEngine::Sprite::Create(Left_Handle_2, {412, 656});
	

	// 右矢印の通常画像を読み込み、スプライトを生成
	Right_Handle_ = TextureManager::Load("UI/Right_Arrow_D.png");
	Right_Sprite_ = KamataEngine::Sprite::Create(Right_Handle_, {740, 656});
	
	// 右矢印を押したときの画像を読み込み、スプライトを生成
	Right_Handle_2 = TextureManager::Load("UI/Pushed_Right_Arrow_D.png");
	Right_Sprite_2 = KamataEngine::Sprite::Create(Right_Handle_2, {740, 656});
	
	// 操作時に表示するUI画像を読み込み、スプライトを生成
	UI_01_Handle_ = TextureManager::Load("UI/UI_01.png");
	UI_01_Sprite_ = KamataEngine::Sprite::Create(UI_01_Handle_, {448, 264});
	

#pragma endregion

#pragma region 1ページ

	// 1ページ目の表示位置を初期化
	tutorialPos_.x = 0;
	tutorialPos_.y = 0;

	// 1ページ目のチュートリアル画像を読み込み
	t_Handle_ = TextureManager::Load("Scenes/tutorial.png");
	// チュートリアル画像のスプライトを生成
	tutorialSprite_ = KamataEngine::Sprite::Create(t_Handle_, tutorialPos_);
	// 画面全体に表示されるようにサイズを設定
	tutorialSprite_->SetSize({1280, 720});

#pragma endregion

#pragma region 2ページ
	
	// 2ページ目の表示位置を初期化
	tutorialPos_2.x = 0;
	tutorialPos_2.y = 0;

	// 2ページ目のチュートリアル画像を読み込み
	t_Handle2_ = TextureManager::Load("axis/axis.jpg");
	// 2ページ目のスプライトを生成
	tutorialSprite2_ = KamataEngine::Sprite::Create(t_Handle2_, tutorialPos_2);

#pragma endregion

	// 決定ボタンの効果音を読み込む
	// 効果音ラボ/ボタン・システム音[1] 決定ボタンを押す2
	Botan_ = Audio::GetInstance()->LoadWave("Sounds/sound/PushDecision2.mp3");

	// カメラの初期化
	camera_.Initialize();
	// ワールドトランスフォームを初期化
	worldTransform_.Initialize();
	worldTransformPlayer_.Initialize();

	// フェードクラスを生成
	fade_ = new Fade();
	// フェードを初期化
	fade_->Initialize();
	// フェードインを開始
	fade_->Start(Fade::Status::FadeIn, 1.0f);
}
// 更新
void Tutorial::Update()
{
	// 1ページ目の表示位置をスプライトに反映
	tutorialSprite_->SetPosition(tutorialPos_);
	
	//  現在のページに応じて入力処理を行う
	switch (page_) 
	{
	case Pages::p1:

		// Dキーを押すと2ページ目へ移動
		if (Input::GetInstance()->TriggerKey(DIK_D))
		{
			page_ = Pages::p2;
		}

		// シーンの終了条件(スキップ)
		if (Input::GetInstance()->TriggerKey(DIK_S))
		{
			// 決定音を再生
			Audio::GetInstance()->PlayWave(Botan_);
			// フェードアウト開始
			phase_ = Phase::kFadeOut;
			fade_->Start(Fade::Status::FadeOut, 1.0f);
			// チュートリアル終了フラグを設定
			finishedTU_ = true;
			// 操作時のUIを表示
			UI_01 = true;
		}

		break;

	case Pages::p2:

		// Aキーを押すと1ページ目へ戻る
		if (Input::GetInstance()->TriggerKey(DIK_A))
		{
			page_ = Pages::p1;
		}

		// シーンの終了条件
		if (Input::GetInstance()->IsTriggerMouse(0))
		{
			// フェードアウト開始
			phase_ = Phase::kFadeOut;
			fade_->Start(Fade::Status::FadeOut, 1.0f);
			// チュートリアル終了フラグを設定
			finishedTU_ = true;
			// 操作時のUIを表示
			UI_01 = true;
		}

		break;
	}

	switch (phase_) 
	{
	case Phase::kMain:
		
		// 通常のチュートリアル表示中は特別な処理を行わない
		/*
		// シーンの終了条件(チュートリアルをスキップ)
		if (Input::GetInstance()->TriggerKey(DIK_S))
		{
		    Audio::GetInstance()->PlayWave(Botan_);
		    // フェードアウト開始
		    phase_ = Phase::kFadeOut;
		    fade_->Start(Fade::Status::FadeOut, 1.0f);
		    finishedTU_ = true;
		}*/

		break;
	case Phase::kFadeIn:
		// フェードアウトを更新
		fade_->Update();
		// フェードインが終了したら通常状態へ移行
		if (fade_->IsFinished()) 
		{
			phase_ = Phase::kMain;
		}
		break;
	case Phase::kFadeOut:
		// フェードアウトを更新
		fade_->Update();
		// フェードアウト終了後、チュートリアル終了フラグを設定
		if (fade_->IsFinished())
		{
			finishedTU_ = true;
		}
		break;
	}
}

void Tutorial::Draw()
{
	// DirectXCommonインスタンスの取得
	DirectXCommon* dxCommon = DirectXCommon::GetInstance();
	// スプライトの描画開始
	Sprite::PreDraw(dxCommon->GetCommandList());
	// 現在のページに応じて描画内容を切り替える
	switch (page_) 
	{
	case Pages::p1:
		// 1ページ目のチュートリアル画像を描画
		tutorialSprite_->Draw();
		// 右矢印を描画
		Right_Sprite_->Draw();
		// Dキーを押している間は押された状態の画像を描画
		if (Input::GetInstance()->PushKey(DIK_D)) 
		{
			Right_Sprite_2->Draw();
		}
		// スキップボタンを描画
		Skip_Sprite_->Draw();
		// Sキーを押している間は押された状態の画像を描画
		if (Input::GetInstance()->PushKey(DIK_S)) 
		{
			Skip_Sprite_2->Draw();
			UI_01 = true;
		}

		break;
	case Pages::p2:
		// 2ページ目のチュートリアル画像を描画
		tutorialSprite2_->Draw();
		// 左矢印を描画
		Left_Sprite_->Draw();
		// Aキーを押している間は押された状態の画像を描画
		if (Input::GetInstance()->PushKey(DIK_A)) 
		{
			Left_Sprite_2->Draw();
		}
		// スタートボタンを描画
		Start_Sprite_->Draw();
		// マウスを押している間は押された状態の画像を描画
		if (Input::GetInstance()->IsPressMouse(0))
		{
			Start_Sprite_2->Draw();
			UI_01 = true;
		}

		break;
	}
	// UI表示フラグが有効な場合は追加UIを描画
	if (UI_01)
	{
		UI_01_Sprite_->Draw();
	}
	// スプライトの描画終了
	Sprite::PostDraw();

	// フェードを描画
	fade_->Draw();
}

// デストラクタ
// 使用したフェードとスプライトを解放する
Tutorial::~Tutorial() 
{
	if (fade_) 
	{
		delete fade_;
		fade_ = nullptr;
	}
	delete tutorialSprite_;
	
	delete tutorialSprite2_;

	delete Skip_Sprite_;
	delete Skip_Sprite_2;

	delete Start_Sprite_;
	delete Start_Sprite_2;

	delete Left_Sprite_;
	delete Left_Sprite_2;

	delete Right_Sprite_;
	delete Right_Sprite_2;

	delete UI_01_Sprite_;
	
}