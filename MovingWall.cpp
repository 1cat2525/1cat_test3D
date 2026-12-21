#include "MovingWall.h"

void MovingWall::Initialize(VECTOR center_, float rangeX_, float speed_)
{
    center = center_;
    startX = center_.x;
    rangeX = rangeX_;
    speed = speed_;
    direction = 1;
}

//==================================================
// 壁を左右に動かす
// deltaScaleを掛けることで、遅いPCでも壁の速さが変わらない
//==================================================
void MovingWall::Update(float deltaScale)
{
    //壁を移動させる
    //deltaScaleを掛けることで、遅いPCでも壁の速さが変わらない
    center.x += speed * direction * deltaScale;

    if (center.x > startX + rangeX)
    {
        center.x = startX + rangeX;
        direction = -1;
    }
    if (center.x < startX - rangeX)
    {
        center.x = startX - rangeX;
        direction = 1;
    }
}

void MovingWall::Draw()
{
    VECTOR minPos = VGet(center.x - size.x / 2, center.y - size.y / 2, center.z - size.z / 2);
    VECTOR maxPos = VGet(center.x + size.x / 2, center.y + size.y / 2, center.z + size.z / 2);

    //赤い壁
    DrawCube3D(minPos, maxPos, GetColor(220, 60, 60), GetColor(120, 20, 20), TRUE);

    //黄色い枠で目立たせる
    DrawLine3D(VGet(minPos.x, minPos.y, minPos.z), VGet(maxPos.x, minPos.y, minPos.z), GetColor(255, 220, 0));
    DrawLine3D(VGet(minPos.x, maxPos.y, minPos.z), VGet(maxPos.x, maxPos.y, minPos.z), GetColor(255, 220, 0));
    DrawLine3D(VGet(minPos.x, minPos.y, maxPos.z), VGet(maxPos.x, minPos.y, maxPos.z), GetColor(255, 220, 0));
    DrawLine3D(VGet(minPos.x, maxPos.y, maxPos.z), VGet(maxPos.x, maxPos.y, maxPos.z), GetColor(255, 220, 0));
}

void MovingWall::PushPlayer(Player& player)
{
    VECTOR minPos = VGet(center.x - size.x / 2, center.y - size.y / 2, center.z - size.z / 2);
    VECTOR maxPos = VGet(center.x + size.x / 2, center.y + size.y / 2, center.z + size.z / 2);

    //プレイヤーの当たり判定（横±50、下-50、上+130）
    bool hitX = player.pos.x + 50 > minPos.x && player.pos.x - 50 < maxPos.x;
    bool hitY = player.pos.y + 130 > minPos.y && player.pos.y - 50 < maxPos.y;
    bool hitZ = player.pos.z + 50 > minPos.z && player.pos.z - 50 < maxPos.z;

    if (hitX && hitY && hitZ)
    {
        //--------------------------------------------------
        // X方向とZ方向、それぞれどれくらいめり込んでいるか調べる
        // めり込みが小さい方向が「当たった面」なので、
        // そちらへ押し戻すとワープしない
        //--------------------------------------------------
        float overlapX =
            (player.pos.x + 50 < maxPos.x ? player.pos.x + 50 : maxPos.x) -
            (player.pos.x - 50 > minPos.x ? player.pos.x - 50 : minPos.x);

        float overlapZ =
            (player.pos.z + 50 < maxPos.z ? player.pos.z + 50 : maxPos.z) -
            (player.pos.z - 50 > minPos.z ? player.pos.z - 50 : minPos.z);

        if (overlapX < overlapZ)
        {
            //左右の面に当たったので、近い方の左右へ押し出す
            if (player.pos.x < center.x)
            {
                player.pos.x = minPos.x - 50;
            }
            else
            {
                player.pos.x = maxPos.x + 50;
            }
        }
        else
        {
            //前後の面に当たったので、近い方の前後へ押し戻す
            if (player.pos.z < center.z)
            {
                player.pos.z = minPos.z - 50;
            }
            else
            {
                player.pos.z = maxPos.z + 50;
            }
        }
    }
}
