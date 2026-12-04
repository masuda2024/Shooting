#include "Fade.h"

#include "algorithm"
using namespace KamataEngine;

// フェードの初期化
void Fade::Initialize() 
{
	// 黒色のフェード表示に使用する白色テクスチャを読み込む
	textureHandle_ = TextureManager::Load("white1x1.png");
	// スプライトを生成する
	sprite_ = KamataEngine::Sprite::Create(textureHandle_, {0, 0});
	// スプライトを画面全体の大きさに設定する
	sprite_->SetSize(Vector2(1280, 720));
	// スプライトの色を黒色に設定する
	sprite_->SetColor(Vector4(0, 0, 0, 1));
}
// フェードの更新処理
void Fade::Update() 
{
	// 現在のフェード状態に応じて処理を切り替える
	switch (status_) 
	{
	case Fade::Status::None:
		// 何もしない
		break;
	case Fade::Status::FadeIn:

		// 1フレーム分の時間を加算する
		counter_ += 1.0f / 60.0f;
		// フェード時間の上限を超えないようにする
		if (counter_ >= duration_)
		{
			counter_ = duration_;
		}
		// 経過時間に応じて黒色の透明度を下げる
		// 最初は黒く、時間経過とともに画面が見えるようになる
		sprite_->SetColor(Vector4(0, 0, 0, 1.0f - std::clamp(counter_ / duration_, 0.0f, 1.0f)));
		break;
	case Fade::Status::FadeOut:

		// 1フレーム分の時間を加算する
		counter_ += 1.0f / 60.0f;
		// フェード時間の上限を超えないようにする
		if (counter_ >= duration_)
		{
			counter_ = duration_;
		}
		// 経過時間に応じて黒色の透明度を上げる
		// 時間経過とともに画面を黒くする
		sprite_->SetColor(Vector4(0, 0, 0, std::clamp(counter_ / duration_, 0.0f, 1.0f)));
		break;
	}
}
// フェードの描画処理
void Fade::Draw()
{
	// フェードが無効の場合は描画しない
	if (status_ == Status::None)
	{
		return;
	}
	// DirectXCommonのインスタンスを取得する
	DirectXCommon* dxCommon = DirectXCommon::GetInstance();
	// スプライトの描画を開始する
	KamataEngine::Sprite::PreDraw(dxCommon->GetCommandList());
	// フェード用スプライトを描画する
	sprite_->Draw();
	// スプライトの描画を終了する
	KamataEngine::Sprite::PostDraw();
}
// フェードの開始処理
void Fade::Start(Status status, float duration)
{
	// フェードの種類を設定する
	status_ = status;
	// フェードにかかる時間を設定する
	duration_ = duration;
	// 経過時間を0に戻す
	counter_ = 0.0f;
}
// フェードを停止する
void Fade::Stop() { status_ = Status::None; }
// フェードが終了したか判定する
bool Fade::IsFinished() const
{
	// 現在のフェード状態を確認する
	switch (status_)
	{
	case Fade::Status::FadeIn:
	case Fade::Status::FadeOut:
		// 経過時間が設定時間以上になったら終了と判定する
		if (counter_ >= duration_)
		{
			return true;
		} else 
		{
			return false;
		}
	}
	// フェードを行っていない場合は終了扱いとする
	return true;
}
