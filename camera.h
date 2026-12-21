#pragma once
#include "DxLib.h"

class Camera
{
public:

    //カメラの回転角度(横？)
    //ゲーム開始時は真反対（180度）を向く
    float angleY = DX_PI_F;

    //上下回転
    float angleX = 0.0f;

    //前フレームのマウスX座標
    int oldMouseX = 0;

    //前フレームのマウスY座標
    int oldMouseY = 0;

    void Update(VECTOR targetPos);
};