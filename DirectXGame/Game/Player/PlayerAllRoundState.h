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

	/// <summary>
	/// 範囲攻撃状態に切り替わった際の初期化を行う。
	/// タイマーをリセットし、範囲攻撃状態を開始する。
	/// </summary>
	/// <param name="player">状態を管理するプレイヤー</param>
	void Initialize(Player* player) override;

	/// <summary>
	/// 範囲攻撃状態の更新処理を行う。
	/// タイマーを進め、一定時間経過後に通常状態へ切り替える。
	/// </summary>
	/// <param name="player">状態を管理するプレイヤー</param>
	void Update(Player* player) override;

private:
	int timer_ = 0;

	static constexpr int kDuration = 180;
};
