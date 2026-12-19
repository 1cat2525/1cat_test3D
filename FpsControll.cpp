#include "DxLib.h"
#include "FpsControll.h"

//前フレームの時間
static int oldTime;

//初期化
void FpsControll_Initialize()
{
    oldTime = GetNowCount();
}

//60FPS待機
void FpsControll_Wait()
{
    while (GetNowCount() - oldTime < 16)
    {
    }

    oldTime = GetNowCount();
}

//==================================================
// デルタタイムの倍率を計算する
//==================================================
// 前回この関数が呼ばれてから何ミリ秒たったかを測り、
// 60FPS（1フレーム約16.7ミリ秒）を基準にした倍率を返す。
//
// 例）16.7ミリ秒たっていたら 1.0（普通の速さ）
//     33.3ミリ秒たっていたら 2.0（遅いPCなので2倍進める）
//      8.3ミリ秒たっていたら 0.5（速いPCなので半分だけ進める）
//==================================================
float FpsControll_GetDeltaScale()
{
    //前回呼ばれた時刻を覚えておく変数
    //staticを付けると、関数が終わっても値が消えない
    static int prevTime = 0;

    //今の時刻（ミリ秒）を取得する
    int nowTime = GetNowCount();

    //初めて呼ばれたときは、前回の時刻がないので1.0を返す
    if (prevTime == 0)
    {
        prevTime = nowTime;
        return 1.0f;
    }

    //前回から何ミリ秒たったか
    int elapsed = nowTime - prevTime;

    //次回のために、今の時刻を覚えておく
    prevTime = nowTime;

    //60FPSの1フレームは約16.7ミリ秒
    //かかった時間を16.7で割ると倍率になる
    float deltaScale = elapsed / 16.7f;

    //倍率が極端にならないように制限する
    //（ウィンドウを動かしたときなど、一瞬止まると倍率が跳ね上がるため）
    if (deltaScale < 0.5f) deltaScale = 0.5f; //速くても半分まで
    if (deltaScale > 2.0f) deltaScale = 2.0f; //遅くても2倍まで

    return deltaScale;
}