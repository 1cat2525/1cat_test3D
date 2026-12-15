#pragma once

#include "DxLib.h"
#include "Block.h"

class Player
{
public:

    //位置
    VECTOR pos;

    //モデル描画位置
    VECTOR modelPos = VGet(0, 0, 0);

    //もでる位置？
    void UpdateModelPosition();

    //ジャンプ
    float jumpPower = 0.0f;

    //地面にいるか
    bool onBlock = false;

    //ジャンプ中
    bool isJump = false;

    //向き
    float playerAngle = 0.0f;

    //向きたい方向
    float targetAngle = 0.0f;

    //モデル
    int modelHandle = -1;

    //モデルロード
    void LoadModel(const char* path);

    void Initialize();

    //向き関数
    void UpdateRotation();

    //ジャンプ周り
    void UpdateJump();

    void Draw();

    //Wキー前移動
    void MoveForward(
        float angleY,
        Block blocks[],
        int blockNum
    );

    //Sキー後ろ移動
    void MoveBack(
        float angleY,
        Block blocks[],
        int blockNum
    );

    //Aキー左移動
    void MoveLeft(
        float angleY,
        Block blocks[],
        int blockNum
    );

    //Dキー右移動
    void MoveRight(
        float angleY,
        Block blocks[],
        int blockNum
    );

    //ジャンプ
    void Jump();

    //上からブロックに乗ったか？
    void CheckLanding(
        Block blocks[],
        int blockNum,
        float oldY
    );

    //下から頭をぶつけたか？
    void CheckCeiling(
        Block blocks[],
        int blockNum,
        float oldY
    );

    //モデル読み込み？
    int GetModelHandle() const;

    int attachIndex = -1;
    float animTime = 0.0f;

    void SetAnimation(int animModel);
    void UpdateAnimation();

    int currentAnim = -1;

    //ジャンプアニメーションを再生中か
    bool isJumpAnimation = false;

    //アニメーションが終了したか
    bool animFinished = false;

    //ジャンプアニメーションの再生状態を設定
    void SetJumpAnimation(bool value);

    //アニメーションが終了したか取得
    bool IsAnimationFinished() const;

    //ジャンプアニメを途中で停止するか
    bool pauseJumpAnimation = false;

    //ジャンプアニメを停止する割合
    //0.3f  30%
    //0.5f  50%
    //0.7f  70%
    float jumpStopRate = 0.5f;
};