#pragma once
#include "KamataEngine.h"

/// <summary>
/// ゲーム内で使用する数学処理をまとめたファイル。
/// 行列の乗算、逆行列、回転行列、アフィン変換などの
/// 3D計算に必要な関数を提供する。
/// また、イージング処理やAABBによる矩形の衝突判定を行う。
/// </summary>

// 行列計算
KamataEngine::Matrix4x4 Multiply(const KamataEngine::Matrix4x4& m1, const KamataEngine::Matrix4x4& m2);
// 転置行列
KamataEngine::Matrix4x4 Inverse(const KamataEngine::Matrix4x4& m);
// 回転行列
KamataEngine::Matrix4x4 MakeRotateMatrix(const KamataEngine::Vector3& rotation);
// アフィン変換
KamataEngine::Matrix4x4 MakeAffineMatrix(KamataEngine::Vector3& scale, KamataEngine::Vector3& rotation, KamataEngine::Vector3& translation);
// イージング
float EaseInOut(float x1, float x2, float t);


/// <summary>
/// 軸に沿った境界ボックス（AABB）を管理する構造体。
/// 最小座標と最大座標を保持し、オブジェクト同士の
/// 衝突判定に使用する。
/// </summary>


// AABB
struct AABB
{
	KamataEngine::Vector3 min;
	KamataEngine::Vector3 max;
};

bool IsCollition(const AABB& aabb1, const AABB& aabb2);