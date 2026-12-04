#include "Game.h"
#include <random>
#include <ctime>
#include <cstdlib>

using namespace KamataEngine;
using namespace MathUtility;



std::random_device seedGenerator;
std::mt19937 randomEngine(seedGenerator());
std::uniform_real_distribution<float> distribution(-1.0f, 1.0f);


// ゲーム全体の初期化処理
void Game::Initialize() 
{
	//デバッグカメラ生成
	debugCamera_ = new DebugCamera(1280, 720);

	// 各種初期化
	// フェード機能の初期化
	InitializeFade();
	// 背景やゲージ、スコア表示の初期化
	InitializeStage();
	// プレイヤーの初期化
	InitializePlayer();
	// 敵キャラクターの初期化
	InitializeEnemies();
	// UIの初期化
	InitializeUI();
	// エフェクトの初期化
	InitializeEffect();
	// 効果音の初期化
	InitializeSound();
	// ワールド変換の初期化
	worldTransform_.Initialize();
	// カメラの初期化
	camera_.Initialize();
}
// ゲーム全体の更新処理
void Game::Update()
{

	// カメラの更新
	UpdateCamera();
	
	// ゲームが進行中の場合のみゲーム内の各要素を更新
	if (gameActive) 
	{
		// 背景の更新
		UpdateStage();
		// プレイヤーと制限時間の更新
		UpdatePlayer();
		// 敵の更新
		UpdateEnemies();
		// スコアの更新
		UpdateScore();
		// エフェクトの更新
		UpdateEffects();
	}
	// ゲームの状態やシーン遷移を更新
	UpdatePhase();
}

// 現在のスコアを取得する
uint32_t Game::GetScore() const { return gameScore_; }
// ゲーム全体の描画処理
void Game::Draw() 
{ 
	// 背景を描画
	DrawBackground();
	// プレイヤーや敵などの3Dモデルを描画
	DrawModel();
	// UIを描画
	DrawUI();
}
// プレイヤーの攻撃と敵の当たり判定を確認
void Game::CheckAllCollisions()
{ 
	// プレイヤーが発射した弾のリストを取得
	const std::list<P_Bullet*>& playerBullets = player_->GetBullets();
	// プレイヤーの範囲攻撃のリストを取得
	const std::list<AllRound*>& allRounds = player_->GetRound();

	#pragma region[ プレイヤーの弾  <<===>>  敵 ]

	AABB aabb1, aabb2;
	// プレイヤーの弾を1つずつ確認
	for (P_Bullet* p_bullet : playerBullets)
	{
		// 弾の当たり判定領域を取得
		aabb1 = p_bullet->GetAABB();
		// すべての敵との当たり判定を確認
		for (Enemy* enemies : enemies_)
		{
			// 敵の当たり判定領域を取得
			aabb2 = enemies->GetAABB();
			// 弾と敵が衝突しているか確認
			if (IsCollition(aabb1, aabb2)) 
			{
				// 弾側の衝突処理
				p_bullet->OnCollition(enemies);
				// 敵側の衝突処理
				enemies->OnCollition(p_bullet);

				//敵を倒してスコアを加算
				gameScore_ += 100;
				// スキルゲージが増加可能な場合はゲージを加算
				if (c_skillUp)
				{
					skill_ += 100.0f;
				}
				// 爆発音と大砲の効果音を再生
				Audio::GetInstance()->PlayWave(explosion_);
				Audio::GetInstance()->PlayWave(cannon_);
				
				// 敵の現在位置を取得
				Vector3 position = enemies->GetPosition();
				// 敵の位置にエフェクトを発生させる
				EffectBorn(position);
				// エフェクト生成間隔用のタイマーを設定
				effectTimer_ = kEffectInterval;
			}
		}
	}
	#pragma endregion

	#pragma region[ プレイヤーの範囲攻撃  <<===>>  敵 ]

	
	AABB aabb3, aabb4;
	// 範囲攻撃を1つずつ確認
	for (AllRound* allRound : allRounds)
	{
		// 範囲攻撃を構成する16個の当たり判定を確認
		for (int i = 0; i < 16; i++)
		{
			// 範囲攻撃の当たり判定領域を取得
			aabb3 = allRound->GetAABB(i);
			// すべての敵との当たり判定を確認
			for (Enemy* enemies : enemies_)
			{
				// 敵の当たり判定領域を取得
				aabb4 = enemies->GetAABB();
				// 範囲攻撃と敵が衝突しているか確認
				if (IsCollition(aabb3, aabb4)) 
				{
					// 範囲攻撃側の衝突処理
					allRound->OnCollition2(enemies);
					// 敵側の衝突処理
					enemies->OnCollition2(allRound);

					// スコアを1000加算
					gameScore_ += 1000;
					// 効果音を再生
					Audio::GetInstance()->PlayWave(explosion_);
					Audio::GetInstance()->PlayWave(cannon_);
				

					// 敵の位置を取得
					Vector3 position = enemies->GetPosition();
					// 敵の位置にエフェクトを発生
					EffectBorn(position);
					// エフェクト生成間隔を設定
					effectTimer_ = kEffectInterval;
				}
			}
		}
	}
	

	#pragma endregion



}

// 敵が倒された位置にエフェクトを発生させる処理
void Game::EffectBorn(Vector3 position) 
{
	// RGBそれぞれにランダムな色を設定
	Vector3 color = {abs(distribution(randomEngine)), abs(distribution(randomEngine)), abs(distribution(randomEngine))};
	// 15個のエフェクトを生成
	for (int32_t i = 0; i < 15; i++) 
	{
		// エフェクトを動的生成
		Effect* effect = new Effect();
		// 回転角度をランダムに設定
		float rotate = distribution(randomEngine) * 3.14f;
		// エフェクトの大きさをランダムに設定
		float size = 0.1f + abs(distribution(randomEngine)) * 0.5f;
		// エフェクトの初期化
		effect->Initialize(modelEffect_, rotate, size, position, color);
		// エフェクト管理用リストに追加
		effects_.push_back(effect);
	}
}
// ゲーム終了時に生成したオブジェクトを解放
Game::~Game() 
{ 
	// デバッグカメラを解放
    delete debugCamera_;

	
	#pragma region エフェクトの解放
	// 生成したすべてのエフェクトを解放
	for (Effect* effect : effects_)
	{
		delete effect;
	}
	// エフェクトリストを空にする
	effects_.clear();
	// エフェクト用モデルを解放
	delete modelEffect_;
	#pragma endregion


	

	
	#pragma region UI
	// ESCキー用スプライトを解放
	delete ESC_Sprite_;
	delete ESC_Sprite_2;

	// ポーズ画面用スプライトを解放
	delete PoseUI_Sprite_;
	delete PoseUI_Sprite_2;

	delete PoseUI2_Sprite_;
	delete PoseUI2_Sprite_2;

	
	#pragma endregion



	// ステージとスコア表示を解放
	delete stage_;
	delete drawNumber_;


	#pragma region プレイヤーの解放

	// プレイヤーを解放
	delete player_;
	// ゲージ表示を解放
	delete graphBar_;
	delete skillBar_;


	#pragma endregion

	#pragma region 敵の解放

	// すべての敵を解放
	for (Enemy* enemies : enemies_)
	{
		delete enemies;
	}
	
	
    #pragma endregion
}

#pragma region 初期化
// フェード機能の初期化
void Game::InitializeFade() 
{
	// 最初の状態をフェードインに設定
	phase_ = Phase::kFadeIn;
	// フェード
	fade_ = new Fade();
	// フェードの初期化
	fade_->Initialize();
	// フェードインを開始
	fade_->Start(Fade::Status::FadeIn, 1.0f);
}
// ステージとゲージ、スコア表示の初期化
void Game::InitializeStage()
{
	// 背景画像を読み込む
	textureHandleStage_ = TextureManager::Load("Scenes/space.png");
	// ステージオブジェクトを生成
	stage_ = new Stage();
	// ステージの初期化
	stage_->Initialize(textureHandleStage_);
	// ゲージ表示用の白色テクスチャを読み込む
	textureHandleGraph_ = TextureManager::Load("white1x1.png");
	// 制限時間ゲージの生成と初期化
	graphBar_ = new GraphBar();
	graphBar_->Initialize(textureHandleGraph_);
	// スキルゲージの生成と初期化
	skillBar_ = new SkillBar();
	skillBar_->Initialize(textureHandleGraph_);
	// スコア表示用の数字テクスチャを読み込む
	textureHandleNumber_ = TextureManager::Load("UI/number.png"); // 320 x 64
	// スコア表示オブジェクトの生成と初期化
	drawNumber_ = new DrawNumber();
	drawNumber_->Initialize(textureHandleNumber_);
}
// プレイヤーの初期化
void Game::InitializePlayer()
{
	// プレイヤーの3Dモデルを読み込む
	modelPlayer_ = Model::CreateFromOBJ("player");
	// プレイヤーの初期位置を設定
	Vector3 position = {-12.0f, -5.0f, 0.0f};
	// プレイヤーオブジェクトを生成
	player_ = new Player();
	// モデル、カメラ、初期位置を渡して初期化
	player_->Initialize(modelPlayer_, &camera_, position);
}

// 敵キャラクターの初期化
void Game::InitializeEnemies()
{
	// 敵の3Dモデルを読み込む
	modelEnemy_ = Model::CreateFromOBJ("Asteroid");
	// 指定された数だけ敵を生成
	for (int i = 0; i < enemyCount; i++) 
	{
		// 敵オブジェクトを生成
		Enemy* enemy = new Enemy();
		// 敵の初期位置をランダムに決定
		Vector3 position = {abs(distribution(randomEngine)) * 25.0f, abs(distribution(randomEngine)) * 20.0f, 0.0f};
		// 敵の初期化
		enemy->Initialize(modelEnemy_, &camera_, position);
		// 敵リストに追加
		enemies_.push_back(enemy);
	}
}
// UIの初期化
void Game::InitializeUI() 
{
	// ESCキーの通常画像を読み込んで配置
	ESC_Handle_ = TextureManager::Load("UI/ESC.png");
	ESC_Sprite_ = KamataEngine::Sprite::Create(ESC_Handle_, {10, 100});
	// ESCキーの押下時画像を読み込んで配置
	ESC_Handle_2 = TextureManager::Load("UI/Pushed_ESC.png");
	ESC_Sprite_2 = KamataEngine::Sprite::Create(ESC_Handle_2, {10, 100});
	// ポーズ画面の通常ボタンを読み込む
	PoseUI_Handle_ = TextureManager::Load("UI/Pose_UI.png");
	PoseUI_Sprite_ = KamataEngine::Sprite::Create(PoseUI_Handle_, {448, 164});
	// ポーズ画面の押下時ボタンを読み込む
	PoseUI_Handle_2 = TextureManager::Load("UI/Pushed_Pose_UI.png");
	PoseUI_Sprite_2 = KamataEngine::Sprite::Create(PoseUI_Handle_2, {448, 164});
	// ポーズ画面の2つ目の通常ボタンを読み込む
	PoseUI2_Handle_ = TextureManager::Load("UI/Pose_UI_2.png");
	PoseUI2_Sprite_ = KamataEngine::Sprite::Create(PoseUI2_Handle_, {448, 364});
	// ポーズ画面の2つ目の押下時ボタンを読み込む
	PoseUI2_Handle_2 = TextureManager::Load("UI/Pushed_Pose_UI_2.png");
	PoseUI2_Sprite_2 = KamataEngine::Sprite::Create(PoseUI2_Handle_2, {448, 364});
}
// エフェクトの初期化
void Game::InitializeEffect() 
{
	// 乱数の初期化
	srand((unsigned)time(NULL));

	// エフェクト表示に使用する3Dモデルを読み込む
	modelEffect_ = Model::CreateFromOBJ("plane");
}
// 効果音の初期化
void Game::InitializeSound()
{
	// 敵を倒したときの爆発音を読み込む
	//  効果音ラボ/戦闘[2]/大爆発1
	explosion_ = Audio::GetInstance()->LoadWave("Sounds/sound/HugeExplosion2.mp3");
	// 大砲の効果音を読み込む
	// 効果音ラボ/戦闘[2]/大砲1
	cannon_ = Audio::GetInstance()->LoadWave("Sounds/sound/Cannon1.mp3");
}

#pragma endregion

#pragma region 更新
// カメラの更新処理
void Game::UpdateCamera()
{
	// デバッグカメラを更新
	debugCamera_->Update();

#ifdef _DEBUG
	// 0キーでデバッグカメラの有効・無効を切り替える
	if (Input::GetInstance()->TriggerKey(DIK_0))
	{
		isDebugCameraActive_ = !isDebugCameraActive_;
	}

#endif // DEBUG
	// デバッグカメラが有効な場合
	if (isDebugCameraActive_)
	{
		// デバッグカメラの行列を取得
		debugCamera_->Update();
		// ビュー行列と射影行列を反映
		camera_.matView = debugCamera_->GetCamera().matView;
		camera_.matProjection = debugCamera_->GetCamera().matProjection;
		// カメラの行列を転送
		camera_.TransferMatrix();
	} else
	{
		// 通常カメラの行列を転送・更新
		camera_.TransferMatrix();
		camera_.UpdateMatrix();
	}
}
// ステージの更新
void Game::UpdateStage(){ stage_->Update(); }
// プレイヤーと制限時間の更新
void Game::UpdatePlayer()
{
	// プレイヤーの移動や攻撃を更新
	player_->Update();
	// 制限時間ゲージを更新
	graphBar_->Update(static_cast<uint32_t>(time_));
	// 制限時間を毎フレーム0.5ずつ減らす
	time_ -= 0.5f;
	// 制限時間が0以下になった場合
	if (time_ < 0) 
	{
		// ゲームオーバー側の終了フラグをON
		finishedGAME2_ = true;
	}
	// スキルゲージの更新
	UpdateSkill();
}
// スキルゲージの更新
void Game::UpdateSkill()
{
	// 現在のスキル値をゲージに反映
	skillBar_->Update(static_cast<uint32_t>(skill_));
	// スキルゲージが最大値に到達し、スキルが未発動の場合
	if (skill_ >= MaxSkill_ && !skillActive_) 
	{
		// プレイヤーに範囲攻撃の発動を要求
		player_->RequestAllRound();
		// スキルゲージを最大値に設定
		skill_ = MaxSkill_;
		// ゲージの加算を停止
		c_skillUp = false;
		// スキル発動中に設定
		skillActive_ = true;
	}

	// スキル発動中の場合
	if (skillActive_) 
	{
		// スキルゲージを毎フレーム減少
		skill_ -= 5.0f;
		// ゲージが0以下になった場合
		if (skill_ <= 0.0f)
		{
			// ゲージを0にする
			skill_ = 0.0f;
			// スキル発動状態を解除
			skillActive_ = false;
			// 再びゲージを加算できるようにする
			c_skillUp = true;
		}
	}
}
// 敵の更新と再生成
void Game::UpdateEnemies()
{
	// すべての敵を更新
	for (Enemy* enemies : enemies_) 
	{
		enemies->Update();
	}
	// 倒された敵をリストから削除
	enemies_.remove_if([](Enemy* enemies) {
		// 敵が死亡状態の場合
		if (enemies->IsE_Dead()) 
		{
			// 敵オブジェクトを解放
			delete enemies;
			// リストから削除する
			return true;
		}
		return false;
	});
	// 敵の数が指定数より少ない場合は再生成
	while (enemies_.size() < enemyCount) 
	{
		// 新しい敵を生成
		Enemy* enemy = new Enemy();
		// 敵の出現位置をランダムに決定
		Vector3 pos = {distribution(randomEngine) * 25.0f, distribution(randomEngine) * 20.0f, 0.0f};
		// 敵の初期化
		enemy->Initialize(modelEnemy_, &camera_, pos);
		// 敵リストに追加
		enemies_.push_back(enemy);
	}
}
// スコア表示の更新
void Game::UpdateScore()
{
	// 現在のスコアを数字表示に反映
	drawNumber_->Update(gameScore_); 
}
// エフェクトの更新
void Game::UpdateEffects()
{
	// すべてのエフェクトを更新
	for (Effect* effect : effects_)
	{
		effect->Update();
	}

	// 終了したエフェクトを削除
	effects_.remove_if([](Effect* effect) {
		// エフェクトが終了している場合
		if (effect->IsFinished()) 
		{
			// オブジェクトを解放
			delete effect;
			// リストから削除
			return true;
		}
		return false;
	});
}
// ゲームのフェーズに応じた更新処理
void Game::UpdatePhase()
{
	switch (phase_)
	{
	case Phase::kPlay:
		// ゲームプレイ中の更新
		UpdatePlay();
		break;

	case Phase::kPose:
		// ポーズ中の更新
		UpdatePose();
		break;

	case Phase::kDeath:
		// ゲームオーバー時の更新
		UpdateDeath();
		break;

	case Phase::kEnemyDeath:
		// ゲームクリア時の更新
		UpdateEnemyDeath();
		break;

	case Phase::kFadeIn:
		// フェードイン中の更新
		UpdateFadeIn();
		break;

	case Phase::kFadeOut:
		// ゲームオーバーへのフェードアウト
		UpdateFadeOut();
		break;

	case Phase::kFadeOut2:
		// ゲームクリアへのフェードアウト
		UpdateFadeOut2();
		break;

	case Phase::kFadeOut3:
		// タイトル画面へのフェードアウト
		UpdateFadeOut3();
		break;
	}
}
// ゲームプレイ中の処理
void Game::UpdatePlay()
{
	// プレイヤーの攻撃と敵の当たり判定を確認
	CheckAllCollisions();

	#pragma region 仮設コード

	/**/
	// Cキーでゲームクリア状態へ移行（仮の処理）
	if (Input::GetInstance()->TriggerKey(DIK_C)) 
	{
		phase_ = Phase::kEnemyDeath;
	}
	// Oキーでゲームオーバー状態へ移行（仮の処理）
	if (Input::GetInstance()->TriggerKey(DIK_O))
	{
		phase_ = Phase::kDeath;
	}

	#pragma endregion

	// ESCキーを押すとポーズ画面に移行
	if (Input::GetInstance()->TriggerKey(DIK_ESCAPE))
	{
		phase_ = Phase::kPose;
	}
}
// ポーズ画面中の処理
void Game::UpdatePose()
{
	// ゲームの進行を停止
	gameActive = false;
	// ESCキーでゲームに復帰
	if (Input::GetInstance()->TriggerKey(DIK_ESCAPE)) 
	{
		// 通常プレイ状態に戻す
		phase_ = Phase::kPlay;
		// ゲームの進行を再開
		gameActive = true;
	}
	// Tキーでタイトル画面への遷移を開始
	if (Input::GetInstance()->TriggerKey(DIK_T)) 
	{
		phase_ = Phase::kFadeOut3;
	}
}
// ゲームオーバー時の処理
void Game::UpdateDeath()
{
	// フェードアウト状態に移行
	phase_ = Phase::kFadeOut;
	// フェードアウト開始
	fade_->Start(Fade::Status::FadeOut, 1.0f);
}
// ゲームクリア時の処理
void Game::UpdateEnemyDeath()
{
	// フェードアウト状態に移行
	phase_ = Phase::kFadeOut2;
	// フェードアウト開始
	fade_->Start(Fade::Status::FadeOut, 1.0f);
}
// フェードインの更新
void Game::UpdateFadeIn() 
{
	// フェードの進行を更新
	fade_->Update();
	// フェードインが終了したらゲームプレイを開始
	if (fade_->IsFinished())
	{
		phase_ = Phase::kPlay;
	}
}
// ゲームオーバー画面へのフェードアウト
void Game::UpdateFadeOut()
{
	// フェードの進行を更新
	fade_->Update();
	// フェード終了後にゲームオーバー遷移フラグをON
	if (fade_->IsFinished()) 
	{
		finishedGAME_ = true;
	}
}
// ゲームクリア画面へのフェードアウト
void Game::UpdateFadeOut2()
{
	// フェードの進行を更新
	fade_->Update();
	// フェード終了後にクリア画面遷移フラグをON
	if (fade_->IsFinished()) 
	{
		finishedGAME2_ = true;
	}
}
// タイトル画面へのフェードアウト
void Game::UpdateFadeOut3() 
{
	// フェードの進行を更新
	fade_->Update();
	// フェード終了後にタイトル画面遷移フラグをON
	if (fade_->IsFinished())
	{
		finishedGAME3_ = true;
	}
}

#pragma endregion

#pragma region 描画
// 背景の描画処理
void Game::DrawBackground() 
{ 
	// DirectXCommonのインスタンスを取得
	DirectXCommon* dxCommon = DirectXCommon::GetInstance(); 
	// スプライト描画開始
	Sprite::PreDraw(dxCommon->GetCommandList());
	// ステージの背景を描画
	stage_->Draw();
	// スプライト描画終了
	Sprite::PostDraw();
	// 深度バッファクリア
	dxCommon->ClearDepthBuffer();
}
// 3Dモデルの描画処理
void Game::DrawModel()
{
	// 3Dモデル描画開始
	Model::PreDraw();

	// プレイヤーを描画
	player_->Draw();
	// すべての敵を描画
	for (Enemy* enemies : enemies_)
	{
		enemies->Draw();
	}
	
	// すべてのエフェクトを描画
	for (Effect* effect : effects_) 
	{
		effect->Draw(camera_);
	}
	// 3Dモデル描画終了
	Model::PostDraw();
}
// UIの描画処理
void Game::DrawUI()
{
	// DirectXCommonのインスタンスを取得
	DirectXCommon* dxCommon = DirectXCommon::GetInstance(); 
	// スプライト描画前処理
	Sprite::PreDraw(dxCommon->GetCommandList());
	// ゲージとスコアを描画
	graphBar_->Draw();
	drawNumber_->Draw();
	// スキルゲージを描画
	skillBar_->Draw();
	// ポーズ関連のUIを描画
	DrawPauseUI();
	// スプライト描画終了
	Sprite::PostDraw();
}
// ポーズ画面とESCキーのUI描画
void Game::DrawPauseUI()
{
	// プレイ中やポーズ関連の状態でESCボタンを表示
	if (phase_ == Phase::kPlay || phase_ == Phase::kFadeIn || phase_ == Phase::kPose || phase_ == Phase::kDeath || phase_ == Phase::kEnemyDeath)
	{
		// ESCキーの通常画像を描画
		ESC_Sprite_->Draw();
		// ESCキーを押している間は押下時画像を表示
		if (Input::GetInstance()->PushKey(DIK_ESCAPE)) 
		{
			ESC_Sprite_2->Draw();
		}
	}

	// ポーズ状態のときだけポーズ画面を表示
	if (phase_ == Phase::kPose)
	{
		// ポーズ画面の通常ボタンを描画
		PoseUI_Sprite_->Draw();
		PoseUI2_Sprite_->Draw();
		// ESCキーを押している間は押下時画像を表示
		if (Input::GetInstance()->PushKey(DIK_ESCAPE))
		{
			PoseUI_Sprite_2->Draw();
		}
		// Tキーを押している間は押下時画像を表示
		if (Input::GetInstance()->PushKey(DIK_T))
		{
			PoseUI2_Sprite_2->Draw();
		}
	}
}

#pragma endregion
