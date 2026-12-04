#include "ClearNumber.h"
using namespace KamataEngine;


// デストラクタ
// 生成した10個の数字スプライトを解放する
ClearNumber::~ClearNumber() 
{
	for (int i = 0; i < 10; i++)
	{
		delete sprite_[i];
	}
}

// 初期化
void ClearNumber::Initialize(uint32_t textureHandle)
{
	// 数字テクスチャのハンドルを保存
	textureHandle_ = textureHandle;
	// 0～9の数字を表示するためのスプライトを生成
	for (int i = 0; i < 10; i++)
	{
		// 数字ごとに横方向へ配置する
		sprite_[i] = Sprite::Create(textureHandle_, {140.0f + size.x * i, 270});
	}
}

// 更新
void ClearNumber::Update(uint32_t number)
{
	// 各スプライトのサイズとテクスチャ範囲を初期化
	for (int i = 0; i < 10; i++)
	{
		sprite_[i]->SetSize(size);
		sprite_[i]->SetTextureRect({0, 0}, size);
	}

	(void)number;

	// 最初に取り出す桁を10億の位に設定
	int32_t digit = 1000000000LL;
	// 10桁分の数字を順番に取り出す
	for (int i = 0; i < 10; i++) 
	{
		// 現在の桁の数字を取得
		int nowNumber = number / digit;
		// テクスチャ内の該当する数字の部分を切り出す
		sprite_[i]->SetTextureRect({size.x * nowNumber, 0}, {size.x, size.y});
		// 表示済みの桁を取り除く
		number %= digit;
		// 次の桁を取り出すために割る数を10分の1にする
		digit /= 10;
	}
}

// 描画
void ClearNumber::Draw() 
{
	// 生成した10個の数字スプライトを描画
	for (int i = 0; i < 10; i++)
	{
		sprite_[i]->Draw();
	}
}
