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
    void MoveForward(float cameraAngleY, Block* blocks, int blockNum, float deltaScale);

    //Sキー後ろ移動
    void MoveBack(float cameraAngleY, Block* blocks, int blockNum, float deltaScale);

    //Aキー左移動
    void MoveLeft(float cameraAngleY, Block* blocks, int blockNum, float deltaScale);

    //Dキー右移動
    void MoveRight(float cameraAngleY, Block* blocks, int blockNum, float deltaScale);

    //ジャンプ
    void Jump();

    //ジャンプ中の上下移動
    //deltaScaleはデルタタイムの倍率（60FPSで1.0）
    void UpdateJump(float deltaScale);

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

    // 現在のアニメーション
    int attachIndex = -1;
    float animTime = 0.0f;
    int currentAnim = -1;
    bool currentIsJumpAnimation = false;

    // ブレンド用: 直前のアニメーション
    int prevAttachIndex = -1;
    float prevAnimTime = 0.0f;
    int prevAnim = -1;
    bool prevIsJumpAnimation = false;

    // ブレンドの進行度（0.0 = 直前のみ、1.0 = 現在のみ）
    float blendRate = 1.0f;
    float blendSpeed = 1.0f / 10.0f;

    // blendFrames: 何フレームかけて切り替えるか（60fpsで10フレーム≒0.17秒）
    void SetAnimation(int animModel, int blendFrames = 10);

    //アニメーションを進める
    //deltaScaleはデルタタイムの倍率（60FPSで1.0）
    void UpdateAnimation(float deltaScale);
    float AdvanceAnimTime(float time, float totalTime, bool isJumpAnim, float deltaScale);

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
    float jumpStopRate = 0.6f;
};