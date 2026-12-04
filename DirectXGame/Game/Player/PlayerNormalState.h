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

	/// <summary>
	/// 通常状態に切り替わった際の初期化を行う。
	/// プレイヤーの通常行動を開始するための準備を行う。
	/// </summary>
	/// <param name="player">状態を管理するプレイヤー</param>
	void Initialize(Player* player) override;

	/// <summary>
	/// プレイヤーの通常状態における更新処理を行う。
	/// 移動や通常攻撃などの行動を管理する。
	/// </summary>
	/// <param name="player">状態を管理するプレイヤー</param>
	void Update(Player* player) override;
};
