#pragma once
#include "PlayerState.h"
#include "Player.h"

/// <summary>
/// プレイヤーの通常状態を管理するクラス。
/// PlayerStateクラスを継承し、通常時のプレイヤーの行動や
/// 攻撃処理などを管理する。
/// プレイヤーが通常状態のときの更新処理を行う。
/// </summary>

class PlayerNormalState : public PlayerState
{
public:
	void Initialize(Player* player) override;

	void Update(Player* player) override;
};
