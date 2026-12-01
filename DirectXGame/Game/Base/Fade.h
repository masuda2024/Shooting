#pragma once
#include"kamataEngine.h"

/// <summary>
/// 画面のフェード演出を管理するクラス。
/// フェードイン、フェードアウト、フェードなしの状態を管理し、
/// スプライトの透明度を時間経過に応じて変化させる。
/// フェードの開始、更新、描画、終了判定を行い、
/// シーン切り替え時の画面遷移演出を担当する。
/// </summary>

class Fade
{
public:
	// フェードの状態
	enum class Status
	{
		None,    // フェードなし
		FadeIn,  // フェードイン中
		FadeOut, // フェードアウト中
	};

	// 初期化
	void Initialize();
	// 更新
	void Update();
	// 描画
	void Draw();
	// フェード開始
	void Start(Status status, float duration);
	// フェード終了
	void Stop();
	// フェード終了判定
	bool IsFinished() const;

private:
	// テクスチャハンドル
	uint32_t textureHandle_ = 0;
	// スプライト
	KamataEngine::Sprite* sprite_ = nullptr;

	// 現在のフェードの状態
	Status status_ = Status::None;
	// フェードの持続時間
	float duration_ = 0.0f;
	// 経過時間カウンター
	float counter_ = 0.0f;
};
