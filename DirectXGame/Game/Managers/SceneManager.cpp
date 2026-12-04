#include "SceneManager.h"

// シーンの種類に応じてシーンを生成する
// Clearシーンの場合はスコアも引き継ぐ
std::unique_ptr<BaseScene> SceneManager::CreateScene(SceneType sceneType, uint32_t score)
{
	std::unique_ptr<BaseScene> newScene;
	// 指定されたシーンの種類によって生成するクラスを切り替える
	switch (sceneType)
	{
	case SceneType::kTitle:
		newScene = std::make_unique<Title>();
		break;

	case SceneType::kTutorial:
		newScene = std::make_unique<Tutorial>();
		break;

	case SceneType::kGame:
		newScene = std::make_unique<Game>();
		break;

	case SceneType::kClear:
	{
		// クリアシーンを生成し、ゲーム中のスコアを設定する
		auto clear = std::make_unique<Clear>();
		clear->SetScore(score);
		newScene = std::move(clear);
		break;
	}

	case SceneType::kOver:
		newScene = std::make_unique<Over>();
		break;

	default:
		return nullptr;
	}
	// シーンが正常に生成された場合は初期化する
	if (newScene) 
	{
		newScene->Initialize();
	}

	return newScene;
}
// シーン管理の初期化
void SceneManager::Initialize()
{ 
	// 最初にタイトルシーンへ移行する
	ChangeScene(SceneType::kTitle);
}
// 現在のシーンを更新する
void SceneManager::Update() 
{
	if (scene_) 
	{
		scene_->Update();
	}
}
// 現在のシーンを描画する
void SceneManager::Draw()
{
	if (scene_) 
	{
		scene_->Draw();
	}
}
// 指定されたシーンへ切り替える
void SceneManager::ChangeScene(SceneType nextScene, uint32_t score) 
{
	// 次のシーンを生成する
	std::unique_ptr<BaseScene> newScene = CreateScene(nextScene, score);
	// シーンが生成できなかった場合は切り替えない
	if (!newScene)
	{
		return;
	}
	// 現在のシーンを新しいシーンに置き換える
	// unique_ptrによって以前のシーンは自動的に解放される
	scene_ = std::move(newScene);
	// 現在のシーンの種類を更新する
	currentSceneType_ = nextScene;
}
// 現在のシーンの終了条件を確認し、必要に応じてシーンを切り替える
void SceneManager::CheckSceneTransition()
{
	switch (currentSceneType_) 
	{
	case SceneType::kTitle:
	{
		// タイトルシーンの終了判定
		auto* title = dynamic_cast<Title*>(scene_.get());
		// タイトル終了後にチュートリアルへ移行する
		if (title && title->IsFinishedT()) 
		{
			ChangeScene(SceneType::kTutorial);
		}
		break;
	}

	case SceneType::kTutorial: 
	{
		// チュートリアルの終了判定
		auto* tutorial = dynamic_cast<Tutorial*>(scene_.get());
		// チュートリアル終了後にゲームへ移行する
		if (tutorial && tutorial->IsFinishedTU()) 
		{
			ChangeScene(SceneType::kGame);
		}
		break;
	}

	case SceneType::kGame:
	{
		// ゲームシーンの終了状態を取得する
		auto* game = dynamic_cast<Game*>(scene_.get());
		// ゲームオーバーの場合はオーバーシーンへ移行する
		if (game && game->IsFinishedGAME())
		{
			ChangeScene(SceneType::kOver);
		}
		// ゲームクリアの場合はスコアを引き継いでクリアシーンへ移行する
		else if (game && game->IsFinishedGAME2()) 
		{
			uint32_t score = game->GetScore();
			ChangeScene(SceneType::kClear, score);
		}
		// タイトルへ戻る要求があればタイトルシーンへ移行する
		else if (game && game->IsFinishedGAME3())
		{
			ChangeScene(SceneType::kTitle);
		}
		break;
	}

	case SceneType::kClear: 
	{
		// クリアシーンの終了判定
		auto* clear = dynamic_cast<Clear*>(scene_.get());
		// タイトルへ戻る場合
		if (clear && clear->IsFinishedC()) 
		{
			ChangeScene(SceneType::kTitle);
		}
		// もう一度ゲームを開始する場合
		else if (clear && clear->IsFinishedC2())
		{
			ChangeScene(SceneType::kGame);
		}
		break;
	}

	case SceneType::kOver:
	{
		// ゲームオーバーシーンの終了判定
		auto* over = dynamic_cast<Over*>(scene_.get());
		// タイトルへ戻る場合
		if (over && over->IsFinishedO()) 
		{
			ChangeScene(SceneType::kTitle);
		}
		// もう一度ゲームを開始する場合
		else if (over && over->IsFinishedO2()) 
		{
			ChangeScene(SceneType::kGame);
		}
		break;
	}

	default:
		break;
	}
}
// タイトルシーンが終了したかどうかを取得する
bool SceneManager::IsFinished() const
{
	// 現在のシーンがタイトルの場合のみ終了判定を行う
	if (currentSceneType_ == SceneType::kTitle)
	{
		auto* title = dynamic_cast<Title*>(scene_.get());

		return title && title->IsFinishedGame();
	}

	return false;
}


