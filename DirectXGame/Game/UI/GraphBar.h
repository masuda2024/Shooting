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
	void Initialize(uint32_t textureHandle) override;
};
