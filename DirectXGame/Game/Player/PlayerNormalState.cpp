#include "PlayerNormalState.h"
#include "PlayerAllRoundState.h"
// 通常状態の初期化
void PlayerNormalState::Initialize(Player*){}
// 通常状態の更新
void PlayerNormalState::Update(Player* player)
{
	// 範囲攻撃の発動要求があれば状態変更
	if (player->ConsumeAllRoundRequest()) 
	{
		// 範囲攻撃状態を生成して切り替える
		player->ChangeState(std::make_unique<PlayerAllRoundState>());
		// 状態変更後は通常状態の処理を終了する
		return;
	}

	// プレイヤーの移動処理
	player->Move();

	// 通常弾の発射処理
	player->Attack();
}