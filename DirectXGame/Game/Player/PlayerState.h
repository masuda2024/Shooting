#pragma once

/// <summary>
/// プレイヤーの状態を管理するステートクラスの基底クラス。
/// 各状態に共通する初期化、更新、描画処理のインターフェースを定義する。
/// 派生クラスで状態ごとの処理を実装し、
/// ステートパターンによってプレイヤーの行動を切り替える。
/// </summary>

class Player;
class PlayerState
{
public:
	virtual ~PlayerState() = default;

	virtual void Initialize(Player*) {}

	virtual void Update(Player* player) = 0;

	virtual void Draw(Player*) {}
};