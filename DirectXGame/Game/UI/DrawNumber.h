#pragma once
#include "KamataEngine.h"

/// <summary>
/// ゲーム中に表示する数値を管理するクラス。
/// 数字のテクスチャを使用してスプライトを生成し、
/// 渡された数値に応じて数字の更新と描画を行う。
/// </summary>

class DrawNumber
{
public:
	// デストラクタ
	~DrawNumber();

	// 初期化
	void Initialize(uint32_t textureHandle);

	// 更新
	void Update(uint32_t number);

	// 描画
	void Draw();

	
private:
	// テクスチャー
	uint32_t textureHandle_;
	// スプライト
	KamataEngine::Sprite* sprite_[10] = {};
	// サイズ
	KamataEngine::Vector2 size = {32.0f, 64.0f};
};
