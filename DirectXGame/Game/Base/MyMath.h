#pragma once
#include "KamataEngine.h"

/// <summary>
/// ゲーム内で使用する数学処理をまとめたファイル。
/// 行列の乗算、逆行列、回転行列、アフィン変換などの
/// 3D計算に必要な関数を提供する。
/// また、イージング処理やAABBによる矩形の衝突判定を行う。
/// </summary>

/// <summary>
/// 2つの行列を乗算する。
/// </summary>
/// <param name="m1">乗算する1つ目の行列</param>
/// <param name="m2">乗算する2つ目の行列</param>
/// <returns>乗算結果の行列</returns>
KamataEngine::Matrix4x4 Multiply(const KamataEngine::Matrix4x4& m1, const KamataEngine::Matrix4x4& m2);

/// <summary>
/// 行列の逆行列を計算する。
/// </summary>
/// <param name="m">逆行列を求める行列</param>
/// <returns>逆行列</returns>
KamataEngine::Matrix4x4 Inverse(const KamataEngine::Matrix4x4& m);

/// <summary>
/// 拡大縮小、回転、平行移動を組み合わせたアフィン変換行列を生成する。
/// </summary>
/// <param name="scale">拡大縮小率</param>
/// <param name="rotation">回転角度</param>
/// <param name="translation">平行移動量</param>
/// <returns>アフィン変換行列</returns>
KamataEngine::Matrix4x4 MakeAffineMatrix(KamataEngine::Vector3& scale, KamataEngine::Vector3& rotation, KamataEngine::Vector3& translation);
// 回転行列
KamataEngine::Matrix4x4 MakeRotateMatrix(const KamataEngine::Vector3& rotation);

/// <summary>
/// イーズイン・イーズアウトによる補間を行う。
/// </summary>
/// <param name="x1">補間開始値</param>
/// <param name="x2">補間終了値</param>
/// <param name="t">補間率（0.0～1.0）</param>
/// <returns>補間後の値</returns>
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

/// <summary>
/// 2つのAABBが重なっているか判定する。
/// </summary>
/// <param name="aabb1">1つ目のAABB</param>
/// <param name="aabb2">2つ目のAABB</param>
/// <returns>衝突している場合はtrue、していない場合はfalse</returns>
bool IsCollition(const AABB& aabb1, const AABB& aabb2);