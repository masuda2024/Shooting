#pragma once
#include <memory>
#include "../Scenes/BaseScene.h"

#include "../Scenes/Title.h"
#include "../Scenes/Tutorial.h"
#include "../Scenes/Game.h"
#include "../Scenes/Clear.h"
#include "../Scenes/Over.h"

/// <summary>
/// ゲーム全体のシーン管理を行うクラス。
/// 現在のシーンの生成、初期化、更新、描画を管理する。
/// シーンの終了フラグを確認して次のシーンへの遷移を行い、
/// ファクトリーパターンを利用して各シーンのインスタンスを生成する。
/// また、シーン間でスコアなどの情報を受け渡す役割を持つ。
/// </summary>

enum class SceneType
{
	kUnknown = 0,
	kTitle,
	kTutorial,
	kGame,
	kClear,
	kOver,
};

class SceneManager 
{
public:

	/// <summary>
	/// シーン管理クラスを初期化する。
	/// 初期シーンを生成して設定する。
	/// </summary>
	void Initialize();
	
	/// <summary>
	/// 現在のシーンを更新する。
	/// シーンの更新とシーン遷移の確認を行う。
	/// </summary>
	void Update();
	
	/// <summary>
	/// 現在のシーンを描画する。
	/// </summary>
	void Draw();

	/// <summary>
	/// 指定されたシーンへ遷移する。
	/// 必要に応じてスコアを次のシーンへ引き継ぐ。
	/// </summary>
	/// <param name="nextScene">遷移先のシーン種類</param>
	/// <param name="score">引き継ぐスコア</param>
	void ChangeScene(SceneType nextScene, uint32_t score = 0);

	/// <summary>
	/// 現在のシーンの種類を取得する。
	/// </summary>
	/// <returns>現在のシーン種類</returns>
	SceneType GetCurrentSceneType() const { return currentSceneType_; }

	/// <summary>
	/// 現在のシーンの終了状態を確認し、必要に応じてシーン遷移を行う。
	/// </summary>
	void CheckSceneTransition();
	
	/// <summary>
	/// ゲーム全体が終了しているか判定する。
	/// </summary>
	/// <returns>終了している場合はtrue、継続中の場合はfalse</returns>
	bool IsFinished() const;

private:
	
	/// <summary>
	/// 指定されたシーン種類に対応するシーンを生成する。
	/// ファクトリーパターンを使用してシーンのインスタンスを作成する。
	/// </summary>
	/// <param name="sceneType">生成するシーンの種類</param>
	/// <param name="score">シーンに引き継ぐスコア</param>
	/// <returns>生成したシーンのインスタンス</returns>
	std::unique_ptr<BaseScene> CreateScene(SceneType sceneType, uint32_t score = 0);

private:
	std::unique_ptr<BaseScene> scene_;
	SceneType currentSceneType_ = SceneType::kUnknown;
};
