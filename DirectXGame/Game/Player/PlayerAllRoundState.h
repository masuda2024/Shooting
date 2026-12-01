#pragma once
#include "PlayerState.h"
#include "Player.h"

/// <summary>
/// プレイヤーの範囲攻撃状態を管理するクラス。
/// PlayerStateクラスを継承し、範囲攻撃発動中の行動を管理する。
/// タイマーによって範囲攻撃状態の継続時間を管理し、
/// 一定時間経過後に通常状態へ戻すための処理を行う。
/// </summary>

class PlayerAllRoundState : public PlayerState
{
public:
	void Initialize(Player* player) override;

	void Update(Player* player) override;

private:
	int timer_ = 0;

	static constexpr int kDuration = 180;
};
