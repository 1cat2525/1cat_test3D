#include "SoundManager.h"

//==================================================
// 初期化
// Assets/Sound/ の音ファイルを読み込む
// 自分の好きな音に差し替えるときは、同じ名前で上書きするだけ
//==================================================
void SoundManager::Initialize()
{
    bgm = LoadSoundMem("Assets/Sound/muse/bgam.wav");
    jumpSe = LoadSoundMem("Assets/Sound/muse/jump.wav");
    goalSe = LoadSoundMem("Assets/Sound/muse/goal.wav");
    stepSe = LoadSoundMem("Assets/Sound/muse/step.wav");

    //音量を調整する（255が最大）
    //BGMはうるさくならないよう小さめ、効果音は普通くらい
    if (bgm != -1) ChangeVolumeSoundMem(150, bgm);
    if (jumpSe != -1) ChangeVolumeSoundMem(120, jumpSe);
    if (goalSe != -1) ChangeVolumeSoundMem(120, goalSe);
    if (stepSe != -1) ChangeVolumeSoundMem(120, stepSe);
}

//==================================================
// BGMをループ再生する
// DX_PLAYTYPE_LOOP で、終わったら最初から繰り返す
//==================================================
void SoundManager::PlayBgm()
{
    if (bgm != -1 && CheckSoundMem(bgm) == 0)
    {
        PlaySoundMem(bgm, DX_PLAYTYPE_LOOP);
    }
}

//ジャンプ音（1回だけ鳴らす）
void SoundManager::PlayJump()
{
    if (jumpSe != -1)
    {
        PlaySoundMem(jumpSe, DX_PLAYTYPE_BACK);
    }
}

//ゴール音（1回だけ鳴らす）
void SoundManager::PlayGoal()
{
    if (goalSe != -1)
    {
        PlaySoundMem(goalSe, DX_PLAYTYPE_BACK);
    }
}

//足音（1回だけ鳴らす）
void SoundManager::PlayStep()
{
    if (stepSe != -1)
    {
        PlaySoundMem(stepSe, DX_PLAYTYPE_BACK);
    }
}
