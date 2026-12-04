#include "Stage.h"
using namespace KamataEngine;
using namespace MathUtility;
// デストラクタ
Stage::~Stage()
{
	// 使用していたスプライトを解放する
	delete sprite_;
	delete sprite2_;
}

// ステージの初期化
void Stage::Initialize(uint32_t TtextureHandle)
{
	// 背景に使用するテクスチャを設定する
	textureHandle_ = TtextureHandle;

	// 画面左端の位置に1枚目の背景スプライトを生成する
	sprite_ = KamataEngine::Sprite::Create(textureHandle_, {0, 0});
	// 1枚目の右側に2枚目の背景スプライトを生成する
	sprite2_ = KamataEngine::Sprite::Create(textureHandle_, {1280, 0});
}

// ステージの更新処理
void Stage::Update()
{
	// 1枚目の背景スプライトの現在位置を取得する
	KamataEngine::Vector2 position = sprite_->GetPosition();
	// 背景を左方向に移動させる
	position.x -= 2;
	// 画面左端まで移動した場合は右端へ戻す
	if (position.x < -1280)
	{
		position.x += 1280;
	}
	// 1枚目の背景の位置を更新する
	sprite_->SetPosition(position);
	// 2枚目の背景を1枚目の右側に配置する
	position.x += 1280;
	sprite2_->SetPosition(position);
}

// ステージの描画処理
void Stage::Draw() 
{
	// 2枚の背景スプライトを描画する
	sprite_->Draw();
	sprite2_->Draw();
}
