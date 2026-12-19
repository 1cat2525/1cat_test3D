#include "Player.h"
#include <cmath>
#include <cstdio>

void Player::Initialize()
{
    pos = VGet(0, 0, 0);
}

//キューブの位置
void Player::Draw()
{
    ////当たり判定の可視化
    //DrawCube3D(
    //    //下
    //    VGet(
    //        pos.x - 50,
    //        pos.y - 50,
    //        pos.z - 50
    //    ),
    //    //上
    //    VGet(
    //        pos.x + 50,
    //        pos.y + 130,
    //        pos.z + 50
    //    ),
    //    GetColor(255, 255, 255),
    //    GetColor(255, 255, 255),
    //    FALSE
    //);

    //ここから下モデル
    MV1SetPosition(
        modelHandle,
        modelPos
    );

    //プレイヤーの向きに合わせてモデルを回転
    MV1SetRotationXYZ(
        modelHandle,
        VGet(
            0,
            playerAngle,
            0
        )
    );

    MV1DrawModel(
        modelHandle
    );
}

//モデル（プレイヤーの位置）
void Player::UpdateModelPosition()
{
    modelPos =
        VGet(
            pos.x,
            pos.y - 50,
            pos.z
        );
}

//モデル
void Player::LoadModel(const char* path)
{
    modelHandle = MV1LoadModel(path);
}

//向きの調整のやつ
void Player::UpdateRotation()
{
    float diff =
        targetAngle -
        playerAngle;

    while (diff > DX_PI_F)
    {
        diff -= DX_TWO_PI_F;
    }

    while (diff < -DX_PI_F)
    {
        diff += DX_TWO_PI_F;
    }

    playerAngle += diff * 0.2f;
}

//ジャンプ周り
void Player::UpdateJump()
{
    //上向きの勢いで移動
    pos.y += jumpPower;

    //重力
    if (onBlock == false)
    {
        jumpPower -= 0.5f;
    }

    //地面
    if (pos.y <= 0.0f)
    {
        pos.y = 0.0f;

        jumpPower = 0.0f;

        isJump = false;
    }
}

//Wキー前移動
void Player::MoveForward(
    float angleY,
    Block blocks[],
    int blockNum
)
{
    float moveX =
        -sinf(angleY) * 5.0f;

    float moveZ =
        cosf(angleY) * 5.0f;

    float oldX = pos.x;

    pos.x += moveX;

    bool hit = false;

    for (int i = 0; i < blockNum; i++)
    {
        if (blocks[i].CheckHit(pos))
        {
            hit = true;
            break;
        }
    }

    if (hit)
    {
        pos.x = oldX;
    }

    float oldZ = pos.z;

    pos.z += moveZ;

    hit = false;

    for (int i = 0; i < blockNum; i++)
    {
        if (blocks[i].CheckHit(pos))
        {
            hit = true;
            break;
        }
    }

    if (hit)
    {
        pos.z = oldZ;
    }
}

//Sキー後ろ移動
void Player::MoveBack(
    float angleY,
    Block blocks[],
    int blockNum
)
{
    //X、Zの移動量
    float moveX =
        sinf(angleY) * 5.0f;

    float moveZ =
        -cosf(angleY) * 5.0f;

    //移動先のx座標を保存
    float oldX = pos.x;

    pos.x += moveX;

    bool hit = false;

    for (int i = 0; i < blockNum; i++)
    {
        if (blocks[i].CheckHit(pos))
        {
            hit = true;
            break;
        }
    }

    if (hit)
    {
        pos.x = oldX;
    }

    //移動先のz座標を保存
    float oldZ = pos.z;

    pos.z += moveZ;

    hit = false;

    for (int i = 0; i < blockNum; i++)
    {
        if (blocks[i].CheckHit(pos))
        {
            hit = true;
            break;
        }
    }

    if (hit)
    {
        pos.z = oldZ;
    }
}

//Aキー左移動
void Player::MoveLeft(
    float angleY,
    Block blocks[],
    int blockNum
)
{
    float moveX =
        -cosf(angleY) * 5.0f;

    float moveZ =
        -sinf(angleY) * 5.0f;

    //移動先のx座標を保存
    float oldX = pos.x;

    pos.x += moveX;

    bool hit = false;

    for (int i = 0; i < blockNum; i++)
    {
        if (blocks[i].CheckHit(pos))
        {
            hit = true;
            break;
        }
    }

    if (hit)
    {
        pos.x = oldX;
    }

    //移動先のz座標を保存
    float oldZ = pos.z;

    pos.z += moveZ;

    hit = false;

    for (int i = 0; i < blockNum; i++)
    {
        if (blocks[i].CheckHit(pos))
        {
            hit = true;
            break;
        }
    }

    if (hit)
    {
        pos.z = oldZ;
    }
}

//Dキー右移動
void Player::MoveRight(
    float angleY,
    Block blocks[],
    int blockNum
)
{
    float moveX =
        cosf(angleY) * 5.0f;

    float moveZ =
        sinf(angleY) * 5.0f;

    //移動先のx座標を保存
    float oldX = pos.x;

    pos.x += moveX;

    bool hit = false;

    for (int i = 0; i < blockNum; i++)
    {
        if (blocks[i].CheckHit(pos))
        {
            hit = true;
            break;
        }
    }

    if (hit)
    {
        pos.x = oldX;
    }

    //移動先のz座標を保存
    float oldZ = pos.z;

    pos.z += moveZ;

    hit = false;

    for (int i = 0; i < blockNum; i++)
    {
        if (blocks[i].CheckHit(pos))
        {
            hit = true;
            break;
        }
    }

    if (hit)
    {
        pos.z = oldZ;
    }
}

//ジャンプ
void Player::Jump()
{
    if (pos.y == 0.0f || onBlock)
    {
        jumpPower = 13.5f;

        isJump = true;
    }
}

//天井判定
void Player::CheckCeiling(
    Block blocks[],
    int blockNum,
    float oldY
)
{
    for (int i = 0; i < blockNum; i++)
    {
        if (
            blocks[i].CheckCeiling(
                pos,
                oldY
            )
            )
        {
            //ブロックの下面へ押し戻す
            pos.y = blocks[i].minPos.y - 130;

            //上昇停止
            jumpPower = 0.0f;
        }
    }
}

//ブロックの上に立ってる判定
void Player::CheckLanding(
    Block blocks[],
    int blockNum,
    float oldY
)
{
    for (int i = 0; i < blockNum; i++)
    {
        if (
            blocks[i].CheckLanding(
                pos,
                oldY
            )
            )
        {
            pos.y =
                blocks[i].maxPos.y + 50;

            jumpPower = 0.0f;

            onBlock = true;

            isJump = false;
        }
    }
}

//モデル読み込み？
int Player::GetModelHandle() const
{
    return modelHandle;
}

//モデルのアニメーションセット
void Player::SetAnimation(int animModel, int blendFrames)
{
    if (currentAnim == animModel)
    {
        return;
    }

    // ブレンド中の古いアニメーションが残っていたら先に外す
    if (prevAttachIndex != -1)
    {
        MV1DetachAnim(modelHandle, prevAttachIndex);
        prevAttachIndex = -1;
        prevAnim = -1;
    }

    // 今のアニメーションを「直前」として残す（すぐには外さない）
    prevAttachIndex = attachIndex;
    prevAnimTime = animTime;
    prevAnim = currentAnim;
    prevIsJumpAnimation = currentIsJumpAnimation;

    currentAnim = animModel;
    currentIsJumpAnimation = isJumpAnimation;

    attachIndex = MV1AttachAnim(
        modelHandle,
        0,
        animModel,
        TRUE
    );

    animTime = 0.0f;
    animFinished = false;

    if (prevAttachIndex != -1)
    {
        // ブレンド開始: 直前100% → 現在0% から
        blendRate = 0.0f;
        blendSpeed = (blendFrames > 0)
            ? 1.0f / (float)blendFrames
            : 1.0f;

        MV1SetAttachAnimBlendRate(modelHandle, prevAttachIndex, 1.0f);
        MV1SetAttachAnimBlendRate(modelHandle, attachIndex, 0.0f);
        MV1SetAttachAnimTime(modelHandle, prevAttachIndex, prevAnimTime);
    }
    else
    {
        // 初回はブレンドなし
        blendRate = 1.0f;
        MV1SetAttachAnimBlendRate(modelHandle, attachIndex, 1.0f);
    }
}

//==========================================
//アニメーションの再生時間を更新
//==========================================
float Player::AdvanceAnimTime(float time, float totalTime, bool isJumpAnim)
{
    if (totalTime <= 0.0f)
    {
        return time;
    }

    if (isJumpAnim)
    {
        float stopTime = totalTime * jumpStopRate;
        if (time < stopTime)
        {
            time += 1.0f;
            if (time > stopTime)
            {
                time = stopTime;
            }
        }
    }
    else
    {
        time += 1.0f;
        if (time >= totalTime)
        {
            time -= totalTime;
        }
    }

    return time;
}

void Player::UpdateAnimation()
{
    if (attachIndex == -1)
    {
        return;
    }

    // 現在のアニメーションを進める
    float totalTime =
        MV1GetAttachAnimTotalTime(modelHandle, attachIndex);
    animTime = AdvanceAnimTime(animTime, totalTime, currentIsJumpAnimation);
    MV1SetAttachAnimTime(modelHandle, attachIndex, animTime);

    if (prevAttachIndex == -1)
    {
        return;
    }

    // 直前のアニメーションも進め続ける
    // （ジャンプアニメなら停止ポーズのままフェードアウトする）
    float prevTotalTime =
        MV1GetAttachAnimTotalTime(modelHandle, prevAttachIndex);
    prevAnimTime = AdvanceAnimTime(prevAnimTime, prevTotalTime, prevIsJumpAnimation);
    MV1SetAttachAnimTime(modelHandle, prevAttachIndex, prevAnimTime);

    // ブレンドを進める
    blendRate += blendSpeed;

    if (blendRate >= 1.0f)
    {
        // ブレンド完了: 直前を外す
        blendRate = 1.0f;
        MV1DetachAnim(modelHandle, prevAttachIndex);
        prevAttachIndex = -1;
        prevAnim = -1;
        MV1SetAttachAnimBlendRate(modelHandle, attachIndex, 1.0f);
    }
    else
    {
        // smoothstepで緩急をつけると、より滑らかに感じる
        float eased = blendRate * blendRate * (3.0f - 2.0f * blendRate);
        MV1SetAttachAnimBlendRate(modelHandle, prevAttachIndex, 1.0f - eased);
        MV1SetAttachAnimBlendRate(modelHandle, attachIndex, eased);
    }
}



//ジャンプアニメーションの再生状態を設定
void Player::SetJumpAnimation(bool value)
{
    isJumpAnimation = value;
}

//アニメーションが終了したか取得
bool Player::IsAnimationFinished() const
{
    return animFinished;
}