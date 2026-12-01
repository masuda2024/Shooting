#pragma once
#include "KamataEngine.h"

/// <summary>
/// ゲージUIの基底クラス。
/// HPやスキルなどの数値を視覚的なバーとして表示するための
/// 共通のテクスチャ、スプライト、サイズ、色などを管理する。
/// 初期化処理は派生クラスで実装し、更新・描画処理の共通部分を提供する。
/// </summary>

class BaseBar
{
public:
	virtual ~BaseBar();

	// 初期化
	virtual void Initialize(uint32_t textureHandle) = 0;

	// 更新
	virtual void Update(uint32_t hp);

	// 描画
	virtual void Draw();

protected:
	// テクスチャ
	uint32_t textureHandle_ = 0;

	// スプライト
	KamataEngine::Sprite* sprite_ = nullptr;
	KamataEngine::Sprite* sprite2_ = nullptr;

	 // バーの設定
	float posY_ = 0.0f;
	float maxWidth_ = 1280.0f;

	// 背景色
	KamataEngine::Vector4 backgroundColor_;

	// ゲージ色
	KamataEngine::Vector4 barColor_;
};