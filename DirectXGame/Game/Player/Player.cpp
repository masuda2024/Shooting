#include "Player.h"

using namespace KamataEngine;
using namespace MathUtility;

// プレイヤーの初期化
void Player::Initialize(KamataEngine::Model* model, KamataEngine::Camera* camera, KamataEngine::Vector3& position)
{
	// プレイヤーのモデルを保存する
	model_ = model;
	// カメラを保存する
	camera_ = camera;
	// ワールド変換を初期化する
	worldTransform_.Initialize();
	// プレイヤーの向きを設定する
	worldTransform_.rotation_.y = std::numbers::pi_v<float> / 2.0f;
	// プレイヤーの初期位置を設定する
	worldTransform_.translation_ = position;
	// 入力情報を取得する
	input_ = KamataEngine::Input::GetInstance();
	// マウスカーソルに追従するレティクルモデルを生成する
	modelCursor_ = Model::CreateFromOBJ("Cursor", true);
	// レティクルのワールド変換を初期化する
	worldTransform3DReticle_.Initialize();
	// レティクルの初期位置を設定する
	worldTransform3DReticle_.translation_ = position;
	// レティクルの向きを設定する
	worldTransform3DReticle_.rotation_.y = std::numbers::pi_v<float> / 2.0f;

	// 初期状態を通常状態にする
	ChangeState(std::make_unique<PlayerNormalState>());
}



// プレイヤーの更新処理
void Player::Update() 
{
	// 現在の状態に応じた処理を実行する
	if (state_)
	{
		state_->Update(this);
	}


	#pragma region 弾
	// 生成されているすべての弾を更新する
	for (P_Bullet* p_bullet : p_bullets_)
	{
		p_bullet->Update();
	}
	//弾を削除する
	p_bullets_.remove_if
	([](P_Bullet* p_bullet) {
		if (p_bullet->IsDead_PB()) 
		{
			delete p_bullet;
			return true;
		}
		return false;
	});

	#pragma endregion

	#pragma region 範囲攻撃
	// 生成されているすべての範囲攻撃を更新する
	for (AllRound* allRound : allRounds_) 
	{
		allRound->Update();
	}
	// 範囲攻撃を削除する
	allRounds_.remove_if
	([](AllRound* allRound){
		if (allRound->IsDead_AR()) 
		{
			delete allRound;
			return true;
		}
		return false;
	});

	#pragma endregion

	#pragma region カーソルをマウス座標に合わせる

	POINT mousePos;
	// マウスカーソルの画面座標を取得する
	GetCursorPos(&mousePos);
	// ゲームウィンドウのハンドルを取得する
	HWND hwnd = KamataEngine::WinApp::GetInstance()->GetHwnd();
	// 画面座標をウィンドウ内の座標に変換する
	ScreenToClient(hwnd, &mousePos);

	// ゲーム画面のサイズを設定する
	float screenWidth = 1280.0f;
	float screenHeight = 720.0f;

	// マウス座標をNDC座標（-1～1）に変換する
	float ndcX = (mousePos.x / screenWidth) * 2.0f - 1.0f;
	float ndcY = 1.0f - (mousePos.y / screenHeight) * 2.0f;

	// カメラ空間
	float tanFov = tanf(camera_->fovAngleY * 0.5f);

	Vector3 rayDirCamera;
	// カメラ空間での視線方向を求める
	rayDirCamera.x = ndcX * camera_->aspectRatio * tanFov;
	rayDirCamera.y = ndcY * tanFov;
	rayDirCamera.z = 1.0f; // ←重要
	// 視線方向を正規化する
	rayDirCamera = Normalize(rayDirCamera);

	// カメラの回転行列を作成する
	Matrix4x4 rotMat = MakeRotateMatrix(camera_->rotation_);

	// カメラ空間の視線方向をワールド空間に変換する
	Vector3 rayDir = TransformNormal(rayDirCamera, rotMat);
	// ワールド空間の視線方向を正規化する
	rayDir = Normalize(rayDir);

	// カメラのワールド座標を取得する
	Vector3 camPos = camera_->translation_;

	// カメラから一定距離離れた位置にレティクルを配置する
	const float kDistance = 50.0f;
	worldTransform3DReticle_.translation_ = camPos + rayDir * kDistance;

	// レティクルのアフィン変換行列を作成する
	worldTransform3DReticle_.TransferMatrix();

	#pragma endregion

	// レティクルのアフィン変換行列を作成する
	worldTransform3DReticle_.matWorld_ = MakeAffineMatrix(worldTransform3DReticle_.scale_, worldTransform3DReticle_.rotation_, worldTransform3DReticle_.translation_);
	// レティクルの行列を定数バッファに転送する
	worldTransform3DReticle_.TransferMatrix();

	// プレイヤーのアフィン変換行列を作成する
	worldTransform_.matWorld_ = MakeAffineMatrix(worldTransform_.scale_, worldTransform_.rotation_, worldTransform_.translation_);
	// プレイヤーの行列を定数バッファに転送する
	worldTransform_.TransferMatrix();

	// プレイヤーのワールド行列を更新する
	worldTransform_.UpdateMatrix();
}

// 移動
void Player::Move()
{
	// キャラクターの移動ベクトル
	Vector3 move = {0, 0, 0};
	// キャラクターの移動速さ
	const float kCharacterSpeed = 0.2f;
	// Aキーが押されたら左に移動する
	if (input_->PushKey(DIK_A))
	{
		move.x -= kCharacterSpeed;
	} 
	// Dキーが押されたら右に移動する
	else if (input_->PushKey(DIK_D)) 
	{
		move.x += kCharacterSpeed;
	}
	// Wキーが押されたら上に移動する
	if (input_->PushKey(DIK_W)) 
	{
		move.y += kCharacterSpeed;
	}
	// Sキーが押されたら下に移動する
	else if (input_->PushKey(DIK_S))
	{
		move.y -= kCharacterSpeed;
	}

	// 座標移動(ベクトルの加算)
	worldTransform_.translation_ += move;

	// プレイヤーの移動可能範囲を設定する
	const float kMoveLimitX = 30.0f;
	const float kMoveLimitY = 20.0f;

	// X座標が移動範囲を超えないように制限する
	worldTransform_.translation_.x = max(worldTransform_.translation_.x, -kMoveLimitX);
	worldTransform_.translation_.x = min(worldTransform_.translation_.x, +kMoveLimitX);
	// Y座標が移動範囲を超えないように制限する
	worldTransform_.translation_.y = max(worldTransform_.translation_.y, -kMoveLimitY);
	worldTransform_.translation_.y = min(worldTransform_.translation_.y, +kMoveLimitY);
}

// プレイヤーの描画処理
void Player::Draw()
{
	// プレイヤー本体を描画する
	model_->Draw(worldTransform_, *camera_);
	// マウスカーソルに追従するレティクルを描画する
	modelCursor_->Draw(worldTransform3DReticle_, *camera_);
	// 生成された通常弾を描画する
	for (P_Bullet* p_bullet : p_bullets_)
	{
		p_bullet->Draw(*camera_);
	}
	// 生成された範囲攻撃を描画する
	for (AllRound* allRound : allRounds_)
	{
		allRound->Draw(*camera_);
	}
}
// プレイヤーの終了処理
Player::~Player() 
{
	// 生成した通常弾をすべて解放する
	for (P_Bullet* p_bullet : p_bullets_)
	{
		delete p_bullet;
	}
	// 生成した範囲攻撃をすべて解放する
	for (AllRound* allRound : allRounds_)
	{
		delete allRound;
	}
	// レティクルのモデルを解放する
	delete modelCursor_;
}

// 通常弾の発射処理
void Player::Attack() 
{
	// 弾の移動速度
	if (input_->IsTriggerMouse(0))
	{
		// 弾の移動速度
		const float kBulletSpeed = 1.0f;
		Vector3 velocity(kBulletSpeed, 0, 0);

		// プレイヤーからレティクルに向かう方向を計算する
		velocity = worldTransform3DReticle_.translation_ - worldTransform_.translation_;
		// 方向ベクトルを正規化して一定速度を設定する
		velocity = Normalize(velocity) * kBulletSpeed;

		// 新しい弾を生成する
		P_Bullet* newBullet = new P_Bullet();
		// プレイヤーの位置と移動方向を設定して初期化する
		newBullet->Initialize(model_, worldTransform_.translation_, velocity);
		// 弾の管理リストに追加する
		p_bullets_.push_back(newBullet);
	}
}

// 範囲攻撃の発射処理
void Player::Attack2()
{ 
	// 発射タイマーカウントダウン
	fireTimer_--;
	// 発射タイマーが0以下になったら範囲攻撃を生成する
	if (fireTimer_ <= 0)
	{
		// 新しい範囲攻撃オブジェクトを生成する
		AllRound* newAllRound = new AllRound();
		// プレイヤーの現在位置を発生位置として初期化する
		newAllRound->Initialize(model_, worldTransform_.translation_);
		// 範囲攻撃の管理リストに追加する
		allRounds_.push_back(newAllRound);

		// 発射タイマーを初期化
		fireTimer_ = kFireInterval;
	}
}
// プレイヤーの状態を変更する
void Player::ChangeState(std::unique_ptr<PlayerState> newState)
{
	// 新しい状態を設定する
	state_ = std::move(newState);
	// 状態が存在する場合は初期化する
	if (state_)
	{ 
		state_->Initialize(this);
	}
}
// 範囲攻撃の発動要求
void Player::RequestAllRound() 
{ 
	allRoundRequested_ = true; 
}
// 発動要求を取得してリセット
bool Player::ConsumeAllRoundRequest()
{
	// 発動要求がある場合
	if (allRoundRequested_)
	{
		// 要求をリセットする
		allRoundRequested_ = false;
		// 発動要求があったことを返す
		return true;
	}
	// 発動要求がなければfalseを返す
	return false;
}



// プレイヤーのワールド座標を取得する
KamataEngine::Vector3 Player::GetWorldPosition()
{
	// ワールド座標を入れる変数
	KamataEngine::Vector3 worldPos;
	// ワールド行列の平行移動成分を取得(ワールド座標)
	worldPos.x = worldTransform_.matWorld_.m[3][0];
	worldPos.y = worldTransform_.matWorld_.m[3][1];
	worldPos.z = worldTransform_.matWorld_.m[3][2];

	return worldPos;
}