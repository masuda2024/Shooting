#pragma once
#include "KamataEngine.h"



// 行列計算
KamataEngine::Matrix4x4 Multiply(const KamataEngine::Matrix4x4& m1, const KamataEngine::Matrix4x4& m2);

KamataEngine::Matrix4x4 Inverse(const KamataEngine::Matrix4x4& m);

KamataEngine::Matrix4x4 MakeRotateMatrix(const KamataEngine::Vector3& rotation);


// アフィン変換
KamataEngine::Matrix4x4 MakeAffineMatrix(KamataEngine::Vector3& scale, KamataEngine::Vector3& rotation, KamataEngine::Vector3& translation);
// イージング
float EaseInOut(float x1, float x2, float t);
// AABB
struct AABB
{
	KamataEngine::Vector3 min;
	KamataEngine::Vector3 max;
};

bool IsCollition(const AABB& aabb1, const AABB& aabb2);