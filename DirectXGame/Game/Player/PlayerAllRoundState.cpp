#include "PlayerAllRoundState.h"
#include "PlayerNormalState.h"
// 範囲攻撃状態の初期化
void PlayerAllRoundState::Initialize(Player*)
{ 
	// 状態開始時にタイマーをリセットする
	timer_ = 0; 
}
// 範囲攻撃状態の更新
void PlayerAllRoundState::Update(Player* player)
{
	// プレイヤーの移動処理
	player->Move();

	// 範囲攻撃の発射処理
	player->Attack2();
	// 状態の経過時間をカウントする
	timer_++;

	// 180フレーム経過したら通常状態に戻す
	if (timer_ >= kDuration)
	{
		// 通常状態を生成して切り替える
		player->ChangeState(std::make_unique<PlayerNormalState>());
		// 状態変更後は処理を終了する
		return;
	}
}
