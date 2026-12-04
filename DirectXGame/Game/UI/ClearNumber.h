#pragma once
#include "KamataEngine.h"

/// <summary>
/// クリア画面に表示するスコアの数字を管理するクラス。
/// 数字のテクスチャを使用してスプライトを生成し、
/// 渡された数値に応じて数字の更新と描画を行う。
/// </summary>

class ClearNumber 
{
public:

	/// <summary>
	/// クリア画面のスコア表示クラスのデストラクタ。
	/// 使用している数字表示用のスプライトを解放する。
	/// </summary>
	~ClearNumber();

	/// <summary>
	/// クリア画面のスコア表示を初期化する。
	/// 数字表示に使用するテクスチャを設定する。
	/// </summary>
	/// <param name="textureHandle">スコア表示に使用するテクスチャハンドル</param>
	void Initialize(uint32_t textureHandle);

	/// <summary>
	/// クリア画面に表示するスコアを更新する。
	/// 渡された数値を各桁に分解し、対応する数字のスプライトを設定する。
	/// </summary>
	/// <param name="number">表示するスコア</param>
	void Update(uint32_t number);

	/// <summary>
	/// クリア画面のスコアを描画する。
	/// 各桁の数字スプライトを描画する。
	/// </summary>
	void Draw();

private:
	// テクスチャー
	uint32_t textureHandle_;
	// スプライト
	KamataEngine::Sprite* sprite_[10] = {};
	// サイズ
	KamataEngine::Vector2 size = {100.0f, 200.0f};
};
