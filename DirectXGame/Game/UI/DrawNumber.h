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

	/// <summary>
	/// 数値表示クラスのデストラクタ。
	/// 使用している数字表示用のスプライトを解放する。
	/// </summary>
	~DrawNumber();

	/// <summary>
	/// 数値表示を初期化する。
	/// 数字表示に使用するテクスチャを設定する。
	/// </summary>
	/// <param name="textureHandle">数字表示に使用するテクスチャハンドル</param>
	void Initialize(uint32_t textureHandle);

	/// <summary>
	/// 表示する数値を更新する。
	/// 渡された数値を各桁に分解し、対応する数字のスプライトを設定する。
	/// </summary>
	/// <param name="number">表示する数値</param>
	void Update(uint32_t number);

	/// <summary>
	/// 数値を画面に描画する。
	/// 各桁の数字スプライトを描画する。
	/// </summary>
	void Draw();

	
private:
	// テクスチャー
	uint32_t textureHandle_;
	// スプライト
	KamataEngine::Sprite* sprite_[10] = {};
	// サイズ
	KamataEngine::Vector2 size = {32.0f, 64.0f};
};
