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

	/// <summary>
	/// ゲージの基底クラスのデストラクタ。
	/// ゲージ表示に使用しているスプライトなどのリソースを解放する。
	/// </summary>
	virtual ~BaseBar();

	/// <summary>
	/// ゲージを初期化する。
	/// 派生クラスでゲージの種類に応じた初期化処理を実装する。
	/// </summary>
	/// <param name="textureHandle">ゲージに使用するテクスチャハンドル</param>
	virtual void Initialize(uint32_t textureHandle) = 0;

	/// <summary>
	/// ゲージの表示状態を更新する。
	/// 渡された数値に応じてゲージの長さなどを変更する。
	/// </summary>
	/// <param name="hp">ゲージの現在値</param>
	virtual void Update(uint32_t hp);

	/// <summary>
	/// ゲージを画面に描画する。
	/// 背景とゲージ本体のスプライトを描画する。
	/// </summary>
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