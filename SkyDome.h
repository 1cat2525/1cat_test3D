#pragma once

#include "DxLib.h"

//スカイドーム（画像を貼った空。画像がなければグラデーション）
class SkyDome
{
public:

    //背景色とカメラの描画距離を設定する
    //DxLib_Initのあとに1回だけ呼ぶ
    void Initialize();

    //空を描く
    //center: 球の中心（プレイヤーの位置を渡す）
    //足場やプレイヤーより先に描くこと
    void Draw(VECTOR center);

private:

    //球の半径
    float radius = 6000.0f;

    //空の画像（読み込めなかったら-1のままグラデーションになる）
    int skyGraph = -1;

    //横の分割数
    static const int SEGMENTS = 36;

    //縦の分割数
    static const int RINGS = 18;

    //高さに応じた空の色を返す
    //heightRate: -1.0（一番下）〜 0.0（地平線）〜 1.0（一番上）
    COLOR_U8 GetSkyColor(float heightRate);

    //球の表面の頂点を1つ作る
    VERTEX3D MakeVertex(
        VECTOR center,
        float angleY,
        float angleX
    );
};