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
	void Initialize(uint32_t textureHandle) override;
};
