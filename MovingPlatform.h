#pragma once
#include "DxLib.h"
#include "Block.h"
#include "Player.h"

//==================================================
// 動く足場
// 左右（X方向）に往復して、乗っているプレイヤーを運ぶ
//==================================================
class MovingPlatform
{
public:
    //minPos: 足場の最小座標 / maxPos: 足場の最大座標
    //rangeX: 左右に動く範囲 / speed: 速さ
    void Initialize(VECTOR minPos, VECTOR maxPos, float rangeX, float speed);

    //足場を動かす。deltaScaleはデルタタイムの倍率
    //乗っているプレイヤーも一緒に運ぶ
    void Update(float deltaScale, Player& player);

    //足場を描く
    void Draw();

    //当たり判定・着地判定で使うために、足場のBlockを返す
    Block* GetBlock();

private:
    //足場そのもの（見た目と当たり判定はBlockに任せる）
    Block block;

    //動き始めたときの中心X座標
    float startCenterX = 0;

    //左右に動く範囲
    float rangeX = 200;

    //速さ
    float speed = 2.0f;

    //動く向き（1: 右、-1: 左）
    float direction = 1;
};
