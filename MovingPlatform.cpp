#include "MovingPlatform.h"

//==================================================
// 初期化
//==================================================
void MovingPlatform::Initialize(VECTOR minPos, VECTOR maxPos, float rangeX_, float speed_)
{
    //足場の位置と大きさを決める
    block.minPos = minPos;
    block.maxPos = maxPos;
    block.isCheckpoint = false;
    block.isActiveCheckpoint = false;
    block.isGoal = false;

    //中心のX座標を覚えておく（往復の基準になる）
    startCenterX = (minPos.x + maxPos.x) / 2.0f;

    rangeX = rangeX_;
    speed = speed_;
    direction = 1;
}

//==================================================
// 足場を動かす
// 乗っているプレイヤーは、足場と同じだけ一緒に動かす
//==================================================
void MovingPlatform::Update(float deltaScale, Player& player)
{
    //今フレームに足場が動く量
    float moveX = speed * direction * deltaScale;

    //--------------------------------------------------
    // プレイヤーが足場に乗っているか調べる
    // ・XとZが足場の範囲の中にある
    // ・Yが足場の上面の少し上にある（立っている高さ）
    //--------------------------------------------------
    //体の幅（±50）まで含めて判定する
    bool onPlatform =
        player.pos.x + 50 > block.minPos.x && player.pos.x - 50 < block.maxPos.x &&
        player.pos.z + 50 > block.minPos.z && player.pos.z - 50 < block.maxPos.z &&
        player.pos.y > block.maxPos.y + 40 &&
        player.pos.y < block.maxPos.y + 60;

    //乗っていたら、プレイヤーも同じだけ運ぶ
    if (onPlatform)
    {
        player.pos.x += moveX;
    }

    //足場を動かす
    block.minPos.x += moveX;
    block.maxPos.x += moveX;

    //--------------------------------------------------
    // 端まで来たら向きを変える
    //--------------------------------------------------
    float centerX = (block.minPos.x + block.maxPos.x) / 2.0f;

    if (centerX > startCenterX + rangeX)
    {
        direction = -1;
    }
    if (centerX < startCenterX - rangeX)
    {
        direction = 1;
    }
}

//==================================================
// 足場を描く
//==================================================
void MovingPlatform::Draw()
{
    block.Draw();
}

//==================================================
// 足場のBlockを返す
//==================================================
Block* MovingPlatform::GetBlock()
{
    return &block;
}
