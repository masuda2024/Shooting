#include "BaseBar.h"

using namespace KamataEngine;

// デストラクタ
// ゲージの背景とゲージ本体のスプライトを解放する
BaseBar::~BaseBar() 
{
	delete sprite_;
	delete sprite2_;

	sprite_ = nullptr;
	sprite2_ = nullptr;
}

// 更新
void BaseBar::Update(uint32_t hp) 
{
	// スプライトが生成されていない場合は処理を終了
	if (!sprite_ || !sprite2_) 
	{
		return;
	}
	// 背景ゲージの色とサイズを設定
	sprite_->SetColor(backgroundColor_);
	sprite_->SetSize({maxWidth_, 30});
	// 現在の数値に応じてゲージ本体の幅を変更
	sprite2_->SetColor(barColor_);
	sprite2_->SetSize({(float)hp, 30});
}

// 描画
void BaseBar::Draw() 
{
	// スプライトが生成されていない場合は処理を終了
	if (!sprite_ || !sprite2_)
	{
		return;
	}
	// 背景ゲージを描画
	sprite_->Draw();
	// 現在の数値を表すゲージを描画
	sprite2_->Draw();
}