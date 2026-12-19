#pragma once

//FPS制御初期化
void FpsControll_Initialize();

//FPS待機
void FpsControll_Wait();

//デルタタイムの倍率を取得する
//60FPSのとき1.0、30FPSのとき2.0になる
float FpsControll_GetDeltaScale();