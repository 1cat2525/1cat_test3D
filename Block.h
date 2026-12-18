#pragma once

#include "DxLib.h"

class Block
{
public:

    //左下奥
    VECTOR minPos;

    //右上手前
    VECTOR maxPos;

    //チェックポイント足場かどうか
    bool isCheckpoint = false;

    //今有効なチェックポイントかどうか
    bool isActiveCheckpoint = false;

    //ゴール足場かどうか
    bool isGoal = false;

    //ブロックの画像を読み込む
    //DxLib_Initのあとに1回だけ呼ぶ
    static void InitializeTexture();

    //描画
    void Draw();

    bool CheckHit(VECTOR playerPos);

    bool CheckLanding
    (
        VECTOR playerPos,
        float oldY
    );

    bool CheckCeiling
    (
        VECTOR playerPos,
        float oldY
    );

private:

    //上面の画像
    static int topTexture;

    //側面の画像
    static int sideTexture;

    //下面の画像（土だけ）
    static int bottomTexture;

    //画像を貼った立方体を描く
    void DrawTexturedCube();

    //立方体の1面を描く
    void DrawFace(
        VECTOR p1,
        VECTOR p2,
        VECTOR p3,
        VECTOR p4,
        VECTOR normal,
        float repeatU,
        float repeatV,
        int graph,
        COLOR_U8 tint
    );

    //チェックポイントの緑の枠を描く
    void DrawCheckpointFrame();

    //ゴールの金色の枠を描く
    void DrawGoalFrame();
};
