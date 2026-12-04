#pragma once
#include "BaseBar.h"
#include "KamataEngine.h"

/// <summary>
/// スキルゲージを管理するクラス。
/// BaseBarクラスを継承し、スキルゲージ専用の初期化処理を行う。
/// スキルの蓄積量をバー形式で表示する。
/// </summary>

class SkillBar : public BaseBar
{
public:

	/// <summary>
	/// スキルゲージを初期化する。
	/// テクスチャを設定し、スキルゲージ表示用のスプライトを生成する。
	/// </summary>
	/// <param name="textureHandle">スキルゲージに使用するテクスチャハンドル</param>
	void Initialize(uint32_t textureHandle) override;
};
