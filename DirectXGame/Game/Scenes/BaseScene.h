#pragma once

/// <summary>
/// シーンの基底クラス。
/// タイトル、チュートリアル、ゲーム、クリア、ゲームオーバーなどの
/// 各シーンに共通する初期化・更新・描画処理のインターフェースを定義する。
/// 派生クラスで各処理を実装する。
/// </summary>

class BaseScene 
{
public:

	/// <summary>
	/// シーンの基底クラスのデストラクタ。
	/// 派生クラスのインスタンスを正しく破棄するための仮想デストラクタ。
	/// </summary>
	virtual ~BaseScene() = default;
	
	/// <summary>
	/// シーンの初期化処理を行う。
	/// 派生クラスで各シーンに応じた初期化処理を実装する。
	/// </summary>
	virtual void Initialize() = 0;

	/// <summary>
	/// シーンの更新処理を行う。
	/// 派生クラスで各シーンに応じた更新処理を実装する。
	/// </summary>
	virtual void Update() = 0;

	/// <summary>
	/// シーンの描画処理を行う。
	/// 派生クラスで各シーンに応じた描画処理を実装する。
	/// </summary>
	virtual void Draw() = 0;
};