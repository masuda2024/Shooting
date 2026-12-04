#pragma once
#include "KamataEngine.h"
#include "BaseBar.h"

/// <summary>
/// ゲームの制限時間を表示するゲージを管理するクラス。
/// BaseBarクラスを継承し、時間ゲージ専用の初期化処理を行う。
/// 残り時間に応じたゲージの表示を行う。
/// </summary>

class GraphBar : public BaseBar
{
public:

	/// <summary>
	/// 制限時間ゲージを初期化する。
	/// テクスチャを設定し、時間ゲージ表示用のスプライトを生成する。
	/// </summary>
	/// <param name="textureHandle">時間ゲージに使用するテクスチャハンドル</param>
	void Initialize(uint32_t textureHandle) override;
};
