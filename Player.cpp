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

//==================================================
// ジャンプ中の上下移動
// deltaScaleはデルタタイムの倍率
// 上下移動と重力の両方に倍率を掛けることで、
// 遅いPCでも同じ高さまで跳べるようになる
// （片方だけに掛けると跳ぶ高さが変わってしまう）
//==================================================
void Player::UpdateJump(float deltaScale)
{
    //上下に移動する
    pos.y += jumpPower * deltaScale;

    //重力はいつでも働かせる
    //（高さ0の場所だけ重力が止まると、リス地で空中を歩けてしまう）
    //足場に乗っているときは、着地判定でjumpPowerが0に戻る
    jumpPower -= 0.5f * deltaScale;
}

//Wキー前移動
    void Player::MoveForward(
        float angleY,
        Block blocks[],
        int blockNum,
        float deltaScale
)
{
    //移動量。デルタタイムの倍率を掛けることで、
    //遅いPCでは1フレームで多めに進み、速さがそろう
    float moveX =
        -sinf(angleY) * 5.0f * deltaScale;

    float moveZ =
        cosf(angleY) * 5.0f * deltaScale;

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
    int blockNum,
    float deltaScale
)
{
    //移動量。デルタタイムの倍率を掛けることで、
    //遅いPCでは1フレームで多めに進み、速さがそろう
    float moveX =
        sinf(angleY) * 5.0f * deltaScale;

    float moveZ =
        -cosf(angleY) * 5.0f * deltaScale;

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
    int blockNum,
    float deltaScale
)
{
    //左方向の移動量
    //前方向（-sin, cos）を左に90度回したものが左方向になる
    float moveX = -cosf(angleY) * 5.0f * deltaScale;
    float moveZ = -sinf(angleY) * 5.0f * deltaScale;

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
    int blockNum,
    float deltaScale
)
{
    //右方向の移動量
    //前方向（-sin, cos）を右に90度回したものが右方向になる
    float moveX = cosf(angleY) * 5.0f * deltaScale;
    float moveZ = sinf(angleY) * 5.0f * deltaScale;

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

//アニメーションの時間を進める
//deltaScaleを掛けることで、遅いPCでも同じ速さで動いて見える
float Player::AdvanceAnimTime(float time, float totalTime, bool isJumpAnim, float deltaScale)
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
            //アニメーションの時間を進める（倍率を掛ける）
            time += 1.0f * deltaScale;

            if (time > stopTime)
            {
                time = stopTime;
            }
        }
    }
    else
    {
        //アニメーションの時間を進める（倍率を掛ける）
        time += 1.0f * deltaScale;

        if (time >= totalTime)
        {
            time -= totalTime;
        }
    }

    return time;
}

//アニメーション全体を進める
//deltaScaleはデルタタイムの倍率
void Player::UpdateAnimation(float deltaScale)
{
    if (attachIndex == -1)
    {
        return;
    }

    // 現在のアニメーションを進める
    float totalTime = MV1GetAttachAnimTotalTime(modelHandle, attachIndex);

    //今のアニメーションの時間を進める
    animTime = AdvanceAnimTime(animTime, totalTime, currentIsJumpAnimation, deltaScale);

    MV1SetAttachAnimTime(modelHandle, attachIndex, animTime);

    if (prevAttachIndex == -1)
    {
        return;
    }

    // 直前のアニメーションも進め続ける
    // （ジャンプアニメなら停止ポーズのままフェードアウトする）
    float prevTotalTime = MV1GetAttachAnimTotalTime(modelHandle, prevAttachIndex);

    //前のアニメーションの時間も進める（ブレンド用）
    prevAnimTime = AdvanceAnimTime(prevAnimTime, prevTotalTime, prevIsJumpAnimation, deltaScale);

    MV1SetAttachAnimTime(modelHandle, prevAttachIndex, prevAnimTime);

    //ブレンド（アニメーションの切り替え）を進める
    //倍率を掛けることで、切り替えの速さがそろう
    blendRate += blendSpeed * deltaScale;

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