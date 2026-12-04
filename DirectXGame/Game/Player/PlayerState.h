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

	/// <summary>
	/// プレイヤー状態クラスのデストラクタ。
	/// 派生クラスのインスタンスを正しく破棄するための仮想デストラクタ。
	/// </summary>
	virtual ~PlayerState() = default;

	/// <summary>
	/// プレイヤー状態の初期化を行う。
	/// 派生クラスで状態ごとの初期化処理を実装する。
	/// </summary>
	/// <param name="">状態を管理するプレイヤー</param>
	virtual void Initialize(Player*) {}

	/// <summary>
	/// プレイヤー状態の更新処理を行う。
	/// 派生クラスで状態ごとの更新処理を実装する。
	/// </summary>
	/// <param name="player">状態を管理するプレイヤー</param>
	virtual void Update(Player* player) = 0;

	/// <summary>
	/// プレイヤー状態に応じた描画処理を行う。
	/// 必要に応じて派生クラスで実装する。
	/// </summary>
	/// <param name="">状態を管理するプレイヤー</param>
	virtual void Draw(Player*) {}
};