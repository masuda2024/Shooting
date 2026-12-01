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
	virtual ~BaseScene() = default;
	
	// シーンの初期化
	virtual void Initialize() = 0;

	// シーンの更新
	virtual void Update() = 0;

	// シーンの描画
	virtual void Draw() = 0;
};