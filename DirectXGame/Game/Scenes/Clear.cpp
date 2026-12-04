#include "Clear.h"


using namespace KamataEngine;
// ゲームクリアシーンの初期化処理
void Clear::Initialize()
{
	// 背景画像の読み込みと配置
	Back_H = TextureManager::Load("Scenes/space.png");
	Back_S = KamataEngine::Sprite::Create(Back_H, {0, 0});
	
	#pragma region UI
	// GAME CLEAR画像の読み込みと配置
	ClearFontHandle_ = TextureManager::Load("UI/GAME_CLEAR.png");
	ClearFontSprite_ = Sprite::Create(ClearFontHandle_, {187, 20});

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

	#pragma endregion

	#pragma region スコア表示
	// クリア画面用の数字テクスチャを読み込む
	textureHandleNumber_ = TextureManager::Load("UI/C_number.png");
	// 数字表示用スプライトを生成
	Number_S_ = Sprite::Create(textureHandleNumber_, {0, 0});
	// スコア表示クラスを生成
	clearNumber_ = new ClearNumber();
	// 数字テクスチャを渡して初期化
	clearNumber_->Initialize(textureHandleNumber_);
	
    #pragma endregion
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
	// フェードインを開始
	fade_->Start(Fade::Status::FadeIn, 1.0f);
}
// ゲーム中に獲得したスコアを受け取る
void Clear::SetScore(uint32_t score) { score_ = score; }
// ゲームクリアシーンの更新処理
void Clear::Update() 
{
	// 受け取ったスコアを数字表示に反映
	clearNumber_->Update(score_);
	// GAME CLEAR画像のサイズを設定
	ClearFontSprite_->SetSize({896, 352});
	// GAME CLEAR画像の表示位置を設定
	ClearFontSprite_->SetPosition({192, 10});
	
	// 現在のシーン状態に応じて処理を切り替える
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
			finishedC_ = true;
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
			finishedC_2 = true;
		}

		break;
	case Phase::kFadeIn:
		// フェードアウトを更新
		fade_->Update();
		// フェードイン終了後に通常状態へ移行
		if (fade_->IsFinished())
		{
			phase_ = Phase::kMain;
		}
		break;
	case Phase::kFadeOut:
		// フェードアウトを更新
		fade_->Update();
		// フェードアウト終了後にシーン終了フラグをON
		if (fade_->IsFinished())
		{
			finishedC_ = true;
		}
		break;
	}
}
// ゲームクリアシーンの描画処理
void Clear::Draw()
{
	// DirectXCommonのインスタンスを取得
	DirectXCommon* dxCommon = DirectXCommon::GetInstance();

	
	// スプライト描画開始
	Sprite::PreDraw(dxCommon->GetCommandList());
	
	// 背景を描画
	Back_S->Draw();
	// GAME CLEAR画像を描画
	ClearFontSprite_->Draw();
	// 獲得スコアを描画
	clearNumber_->Draw();
	// リトライボタンを描画
	UI_RSprite_->Draw();
	// Rキーを押している間は押下時画像を表示
	if (Input::GetInstance()->PushKey(DIK_R))
	{
		UI_RSprite_2->Draw();
	}
	// タイトルボタンを描画
	UI_TSprite_->Draw();
	// Tキーを押している間は押下時画像を表示
	if (Input::GetInstance()->PushKey(DIK_T))
	{
		UI_TSprite_2->Draw();
	}
	// スプライト描画終了
	Sprite::PostDraw();

	// フェードを描画
	fade_->Draw();
}
// ゲームクリアシーンの終了処理
Clear::~Clear() 
{
	// フェード機能を解放
	delete fade_;
	// 背景スプライトを解放
	delete Back_S;
	// GAME CLEAR画像を解放
	delete ClearFontSprite_;
	// ボタンのスプライトを解放
	delete UI_RSprite_;
	delete UI_RSprite_2;
	delete UI_TSprite_;
	delete UI_TSprite_2;
	// スコア表示関連のオブジェクトを解放
	delete clearNumber_;
	delete Number_S_;
}