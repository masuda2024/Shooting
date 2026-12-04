#pragma once
#include "KamataEngine.h"

/// <summary>
/// ステージの背景表示を管理するクラス。
/// 背景に使用するテクスチャやスプライトを管理し、
/// ステージの初期化、更新、描画を行う。
/// </summary>

class Stage 
{
public:

	/// <summary>
	/// ステージのデストラクタ。
	/// 使用しているスプライトなどのリソースを解放する。
	/// </summary>
	~Stage();

	/// <summary>
	/// ステージを初期化する。
	/// テクスチャを設定し、背景用スプライトを生成する。
	/// </summary>
	/// <param name="TtextureHandle">背景に使用するテクスチャハンドル</param>
	void Initialize(uint32_t TtextureHandle);

	/// <summary>
	/// ステージの状態を更新する。
	/// </summary>
	void Update();

	/// <summary>
	/// ステージの背景を描画する。
	/// </summary>
	void Draw();

private:
	// テクスチャハンドル
	uint32_t textureHandle_ = 0;

	// スプライト
	KamataEngine::Sprite* sprite_ = nullptr;
	KamataEngine::Sprite* sprite2_ = nullptr;
};
