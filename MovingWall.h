#pragma once
#include "DxLib.h"
#include "Player.h"

//細長い足場を横切って、プレイヤーを押し出す壁
class MovingWall
{
public:
    //center: 壁の中心 / rangeX: 左右に動く範囲 / speed: 速さ
    void Initialize(VECTOR center, float rangeX, float speed);

    //壁を動かす
    //deltaScaleはデルタタイムの倍率（60FPSで1.0）
    void Update(float deltaScale);

    void Draw();

    //壁に当たったプレイヤーを押し出す
    void PushPlayer(Player& player);

private:
    VECTOR center = VGet(0, 0, 0);
    VECTOR size = VGet(40, 200, 300); //幅・高さ・奥行き
    float startX = 0;
    float rangeX = 250;
    float speed = 2.5f;
    float direction = 1;
};
