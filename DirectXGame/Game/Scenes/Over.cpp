#include "Over.h"


using namespace KamataEngine;
// ゲームオーバーシーンの初期化処理
void Over::Initialize()
{
	#pragma region UI
	// GAME OVER画像の読み込みと配置
	OverFontHandle_ = TextureManager::Load("UI/GAME_OVER.png");
	OverFontSprite_ = Sprite::Create(OverFontHandle_, {187, 20});

	// Rキーのリトライボタン（通常時）
	UI_R_Handle_ = TextureManager::Load("UI/R_Retry.png");
	UI_RSprite_ = Sprite::Create(UI_R_Handle_, {246, 614});

	// Rキーのリトライボタン（押下時）
	UI_R_Handle_2 = TextureManager::Load("UI/Pushed_R_Retry.png");
	UI_RSprite_2 = Sprite::Create(UI_R_Handle_2, {246, 614});

	// Tキーのタイトルボタン（通常時）
	UI_T_Handle_ = TextureManager::Load("UI/T_Title.png");
	UI_TSprite_ = Sprite::Create(UI_T_Handle_, {650, 614});

	// Tキーのタイトルボタン（押下時）
	UI_T_Handle_2 = TextureManager::Load("UI/Pushed_T_Title.png");
	UI_TSprite_2 = Sprite::Create(UI_T_Handle_2, {650, 614});

	#pragma region UI
	// 決定音の読み込み
	// Springin ボタン・システム(1)　決定2
	Botan_ = Audio::GetInstance()->LoadWave("Sounds/sound/Decision2.mp3");

	// カメラの初期化
	camera_.Initialize();
	// ワールド変換の初期化
	worldTransform_.Initialize();	
	// フェード機能の生成と初期化
	fade_ = new Fade();
	fade_->Initialize();
	// フェードイン開始
	fade_->Start(Fade::Status::FadeIn, 1.0f);
}
// ゲームオーバーシーンの更新処理
void Over::Update()
{

	
	// GAME OVER画像のサイズを設定
	OverFontSprite_->SetSize({896, 352});

	// シーンの状態に応じて処理を切り替える
	switch (phase_)
	{
	case Phase::kMain:

		// Tキーでタイトル画面に戻る
		if (Input::GetInstance()->TriggerKey(DIK_T))
		{
			// 決定音を再生
			Audio::GetInstance()->PlayWave(Botan_);
			// フェードアウト開始
			phase_ = Phase::kFadeOut;
			fade_->Start(Fade::Status::FadeOut, 1.0f);
			// タイトル画面への遷移フラグをON
			finishedO_ = true;
		}
		// Rキーでゲームをリトライする
		if (Input::GetInstance()->TriggerKey(DIK_R)) 
		{
			// 決定音を再生
			Audio::GetInstance()->PlayWave(Botan_);
			// フェードアウト開始
			phase_ = Phase::kFadeOut;
			fade_->Start(Fade::Status::FadeOut, 1.0f);
			// リトライフラグをON
			finishedO_2 = true;
		}

		break;
	case Phase::kFadeIn:
		// フェードインを更新
		fade_->Update();
		// フェードイン終了後に通常状態へ移行
		if (fade_->IsFinished())
		{
			phase_ = Phase::kMain;
		}
		break;
	case Phase::kFadeOut:
		// フェードインを更新
		fade_->Update();
		// フェードアウト終了後にシーン終了フラグをON
		if (fade_->IsFinished()) 
		{
			finishedO_ = true;
		}
		break;
	}
}
// ゲームオーバーシーンの描画処理
void Over::Draw()
{
	// DirectXCommonインスタンスの取得
	DirectXCommon* dxCommon = DirectXCommon::GetInstance();
	// 3Dモデルの描画開始と終了
	Model::PreDraw();
	Model::PostDraw();
	// スプライト描画開始
	Sprite::PreDraw(dxCommon->GetCommandList());
	// GAME OVER画像を描画
	OverFontSprite_->Draw();
	
	// リトライボタンを描画
	UI_RSprite_->Draw();
	// Rキーを押している間は押下時の画像を表示
	if (Input::GetInstance()->PushKey(DIK_R))
	{
		UI_RSprite_2->Draw();
	}
	// タイトルボタンを描画
	UI_TSprite_->Draw();
	// Tキーを押している間は押下時の画像を表示
	if (Input::GetInstance()->PushKey(DIK_T)) 
	{
		UI_TSprite_2->Draw();
	}
	// スプライト描画終了
	Sprite::PostDraw();

	// フェードを描画
	fade_->Draw();
}
// ゲームオーバーシーンの終了処理
Over::~Over()
{

	// フェード機能の解放
	delete fade_;

	// GAME OVER画像の解放
	delete OverFontSprite_;
	// ボタンのスプライトを解放
	delete UI_RSprite_;
	delete UI_RSprite_2;
	delete UI_TSprite_;
	delete UI_TSprite_2;
}