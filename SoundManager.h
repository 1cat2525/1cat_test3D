#pragma once
#include "DxLib.h"

//==================================================
// 効果音とBGMの担当
// 音ファイルは Assets/Sound/ に置く
// ファイルがなくてもエラーにならず、音が出ないだけ
//==================================================
class SoundManager
{
public:
    //音ファイルを読み込む（最初に1回だけ呼ぶ）
    void Initialize();

    //BGMをループ再生する
    void PlayBgm();

    //ジャンプ音
    void PlayJump();

    //ゴール音
    void PlayGoal();

    //足音（歩いている間、一定間隔で呼ぶ）
    void PlayStep();

private:
    //読み込んだ音のハンドル（読み込めなかったら-1）
    int bgm = -1;
    int jumpSe = -1;
    int goalSe = -1;
    int stepSe = -1;
};
