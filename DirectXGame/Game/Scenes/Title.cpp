#include "Title.h"
using namespace KamataEngine;

// タイトルシーンの初期化処理
void Title::Initialize()
{
	// 背景画像の読み込みとスプライト生成
	Back_H = TextureManager::Load("Scenes/space.png");
	Back_S = KamataEngine::Sprite::Create(Back_H, {0, 0 });
	// クレジット画像の読み込みと配置
	CreditsHandle_ = TextureManager::Load("Scenes/Credits.png");
	CreditsSprite_ = KamataEngine::Sprite::Create(CreditsHandle_, {10, 518});
	
	// タイトル文字の読み込みと配置
	Title_Text_H_ = TextureManager::Load("Scenes/Title_text.png");
	Title_Text_S_ = KamataEngine::Sprite::Create(Title_Text_H_, {290, -100});
	Title_Text_S_->SetSize({700, 212});


	#pragma region UI

	// STARTボタンの通常画像
	T_StartHandle_ = TextureManager::Load("UI/TitleUI.png");
	T_StartSprite_ = KamataEngine::Sprite::Create(T_StartHandle_, {448, 364});
	// STARTボタンを押したときの画像
	T_StartHandle_2 = TextureManager::Load("UI/Pushed_TitleUI.png");
	T_StartSprite_2 = KamataEngine::Sprite::Create(T_StartHandle_2, {448, 364});


	// ポーズ画面の背景画像
	Finish_ = TextureManager::Load("UI/FinishUI.png");
	Finish_S_ = KamataEngine::Sprite::Create(Finish_, {234, 164});
	Finish_S_->SetSize({812, 406});



	// ポーズ画面の選択肢A
	Finish_A = TextureManager::Load("UI/FinishA.png");//534
	Finish_S_A = KamataEngine::Sprite::Create(Finish_A, {284, 414});
	Finish_S_A->SetSize({250, 125});
	// ポーズ画面の選択肢B
	Finish_B = TextureManager::Load("UI/FinishB.png");
	Finish_S_B = KamataEngine::Sprite::Create(Finish_B, {746, 414});
	Finish_S_B->SetSize({250, 125});

	// ポーズ画面に表示する追加画像
	Finish_C = TextureManager::Load("UI/Finish_C.png");
	Finish_S_C = KamataEngine::Sprite::Create(Finish_C, {20, 20});

	
	#pragma	endregion	




	// 決定ボタンの効果音を読み込む
	//効果音ラボ/ボタン・システム音[1] 決定ボタンを押す2
	Botan_ = Audio::GetInstance()->LoadWave("Sounds/sound/PushDecision2.mp3");

	// カメラの初期化
	camera_.Initialize();
	// ワールド変換の初期化
	worldTransform_.Initialize();

	// フェード機能の生成と初期化
	fade_ = new Fade();
	fade_->Initialize();
	// 画面を黒から徐々に表示するフェードインを開始
	fade_->Start(Fade::Status::FadeIn, 1.0f);
}

void Title::Update()
{
	// タイトル文字の現在位置を取得
	KamataEngine::Vector2 T_Text_Pos = Title_Text_S_->GetPosition();
	// タイトル文字を下方向に移動させる
	if (t_texMove)
	{
		T_Text_Pos.y += 1.0f;
	}
	// 移動後の位置をスプライトに反映
	Title_Text_S_->SetPosition(T_Text_Pos);
	// タイトル文字が指定位置に到達したら移動を停止
	if (T_Text_Pos.y == 100.0f)
	{
		t_texMove = false;
	}

	// 点滅処理用のタイマーを加算
	blinkTimer_++;
	// タイマーが60になったら0に戻す
	if (blinkTimer_ >= 60) 
	{
		blinkTimer_ = 0;
	}

	// 現在のシーン状態に応じて処理を切り替える
	switch (phase_)
	{
	case Phase::kMain:

		// SPACEキーまたはマウス左クリックでゲーム開始
		if (Input::GetInstance()->TriggerKey(DIK_SPACE) || Input::GetInstance()->IsTriggerMouse(0))
		{
			// 決定音を再生
			Audio::GetInstance()->PlayWave(Botan_);
			// フェードアウト開始
			phase_ = Phase::kFadeOut;
			fade_->Start(Fade::Status::FadeOut, 1.0f);
			// タイトルシーン終了フラグをON
			finishedTitle_ = true;
		}

		// ESCキーを押すとポーズ画面を表示
		if (Input::GetInstance()->TriggerKey(DIK_ESCAPE))
		{
			Audio::GetInstance()->PlayWave(Botan_);
			phase_ = Phase::kPose;
		}



		break;
	case Phase::kPose:
		// Dキーでタイトル画面に戻る
		if (Input::GetInstance()->TriggerKey(DIK_D))
		{
			Audio::GetInstance()->PlayWave(Botan_);
			phase_ = Phase::kMain;
		}

		// Aキーでゲーム終了フラグをON
		if (Input::GetInstance()->TriggerKey(DIK_A)) 
		{
			Audio::GetInstance()->PlayWave(Botan_);
			finishedGame_ = true;
		}

		break;
	case Phase::kFadeIn:
		// フェードインの進行を更新
		fade_->Update();
		// フェードインが終了したら通常状態に移行
		if (fade_->IsFinished())
		{
			phase_ = Phase::kMain;
		}
		break;
	case Phase::kFadeOut:
		// フェードアウトの進行を更新
		fade_->Update();
		// フェードアウト終了後にタイトルシーン終了フラグをON
		if (fade_->IsFinished())
		{
			finishedTitle_ = true;
		}
		break;
	}
}
// タイトルシーンの描画処理
void Title::Draw() 
{
	// スプライト描画開始
	Sprite::PreDraw();
	// 背景を描画
	Back_S->Draw();
	// クレジットを描画
	CreditsSprite_->Draw();
	// タイトル文字を描画
	Title_Text_S_->Draw();


	// タイマーの値に応じてSTARTボタンを点滅させる
	if (blinkTimer_ % 60 >= 30)
	{
		// マウス左ボタンを押している間は押下時の画像を表示
		if (Input::GetInstance()->IsPressMouse(0))
		{
			T_StartSprite_2->Draw();
		} else
		{
			T_StartSprite_->Draw();
		}
	}
	
	// 追加UIを描画
	Finish_S_C->Draw();
	// ポーズ状態のときだけポーズ画面を描画
	if (phase_ == Phase::kPose)
	{
		Finish_S_->Draw();
		Finish_S_A->Draw();
		Finish_S_B->Draw();
	} 




	// スプライト描画終了
	Sprite::PostDraw();

	// フェードを画面に重ねて描画
	fade_->Draw();
}
// タイトルシーンの終了処理
Title::~Title() 
{

	// フェード機能の解放
	delete fade_;
	// 背景スプライトの解放
	delete Back_S;
	
	// タイトル関連スプライトの解放
	delete titleSprite_;
	delete CreditsSprite_;
	delete Title_Text_S_;

	// STARTボタンのスプライトを解放
	delete T_StartSprite_;
	delete T_StartSprite_2;

	// ポーズ画面のスプライトを解放
	delete Finish_S_;
	delete Finish_S_A;
	delete Finish_S_B;
	delete Finish_S_C;
}