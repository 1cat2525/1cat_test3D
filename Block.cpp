#include "Block.h"

//静的メンバの実体
int Block::topTexture = -1;
int Block::sideTexture = -1;
int Block::bottomTexture = -1;

void Block::InitializeTexture()
{
    //ブロックの画像を読み込む
    //（ファイルがなければ-1になって、今までの色で描かれる）
    topTexture = LoadGraph("Assets/Block/block_top.png");
    sideTexture = LoadGraph("Assets/Block/block_side.png");
    bottomTexture = LoadGraph("Assets/Block/block_bottom.png");
}

void Block::DrawFace(
    VECTOR p1,
    VECTOR p2,
    VECTOR p3,
    VECTOR p4,
    VECTOR normal,
    float repeatU,
    float repeatV,
    int graph,
    COLOR_U8 tint
)
{
    VERTEX3D vertex[6];

    VECTOR pos[4] = { p1, p2, p3, p4 };
    float u[4] = { 0.0f, repeatU, repeatU, 0.0f };
    float v[4] = { 0.0f, 0.0f, repeatV, repeatV };

    //四角形を三角形2つに分ける
    int index[6] = { 0, 1, 2, 0, 2, 3 };

    for (int i = 0; i < 6; i++)
    {
        vertex[i].pos = pos[index[i]];
        vertex[i].norm = normal;
        vertex[i].dif = tint;
        vertex[i].spc = GetColorU8(0, 0, 0, 0);
        vertex[i].u = u[index[i]];
        vertex[i].v = v[index[i]];
        vertex[i].su = 0.0f;
        vertex[i].sv = 0.0f;
    }

    DrawPolygon3D(vertex, 2, graph, FALSE);
}

void Block::DrawTexturedCube()
{
    float sizeX = maxPos.x - minPos.x;
    float sizeY = maxPos.y - minPos.y;
    float sizeZ = maxPos.z - minPos.z;

    //100の大きさで画像1枚分になるように繰り返す
    float repeatX = sizeX / 100.0f;
    float repeatY = sizeY / 100.0f;
    float repeatZ = sizeZ / 100.0f;

    //チェックポイントは少し色を変える
    COLOR_U8 tint = GetColorU8(255, 255, 255, 255);
    if (isActiveCheckpoint)
    {
        tint = GetColorU8(255, 255, 180, 255);
    }
    else if (isCheckpoint)
    {
        tint = GetColorU8(200, 255, 200, 255);
    }

    //立方体の8つの角
    VECTOR a = VGet(minPos.x, minPos.y, minPos.z);
    VECTOR b = VGet(maxPos.x, minPos.y, minPos.z);
    VECTOR c = VGet(maxPos.x, minPos.y, maxPos.z);
    VECTOR d = VGet(minPos.x, minPos.y, maxPos.z);
    VECTOR e = VGet(minPos.x, maxPos.y, minPos.z);
    VECTOR f = VGet(maxPos.x, maxPos.y, minPos.z);
    VECTOR g = VGet(maxPos.x, maxPos.y, maxPos.z);
    VECTOR h = VGet(minPos.x, maxPos.y, maxPos.z);

    //画像が1を超えて繰り返せるようにする
    SetTextureAddressModeUV(DX_TEXADDRESS_WRAP, DX_TEXADDRESS_WRAP);
    SetUseBackCulling(FALSE);

    //上面
    DrawFace(e, f, g, h, VGet(0, 1, 0),
        repeatX, repeatZ, topTexture, tint);

    //下面（土だけの画像。なければ側面の画像で代用）
    DrawFace(d, c, b, a, VGet(0, -1, 0),
        repeatX, repeatZ,
        (bottomTexture != -1) ? bottomTexture : sideTexture,
        tint);

    //手前（Z+側）
    DrawFace(h, g, c, d, VGet(0, 0, 1),
        repeatX, repeatY, sideTexture, tint);

    //奥（Z-側）
    DrawFace(f, e, a, b, VGet(0, 0, -1),
        repeatX, repeatY, sideTexture, tint);

    //右（X+側）
    DrawFace(g, f, b, c, VGet(1, 0, 0),
        repeatZ, repeatY, sideTexture, tint);

    //左（X-側）
    DrawFace(e, h, d, a, VGet(-1, 0, 0),
        repeatZ, repeatY, sideTexture, tint);

    //設定を元に戻す
    SetTextureAddressModeUV(DX_TEXADDRESS_CLAMP, DX_TEXADDRESS_CLAMP);
}

void Block::DrawCheckpointFrame()
{
    //有効なチェックポイントは黄緑、まだ踏んでいないものは緑
    int frameColor = isActiveCheckpoint
        ? GetColor(180, 255, 0)
        : GetColor(0, 255, 100);

    //上面の少し上に枠を描く
    float y = maxPos.y + 2.0f;

    //線は細いので、少しずつ内側にずらして3重に描く
    for (int i = 0; i < 3; i++)
    {
        float inset = 2.0f + i * 5.0f;

        VECTOR p1 = VGet(minPos.x + inset, y, minPos.z + inset);
        VECTOR p2 = VGet(maxPos.x - inset, y, minPos.z + inset);
        VECTOR p3 = VGet(maxPos.x - inset, y, maxPos.z - inset);
        VECTOR p4 = VGet(minPos.x + inset, y, maxPos.z - inset);

        DrawLine3D(p1, p2, frameColor);
        DrawLine3D(p2, p3, frameColor);
        DrawLine3D(p3, p4, frameColor);
        DrawLine3D(p4, p1, frameColor);
    }

    //四隅の縦の枠（横から見ても分かるように）
    DrawLine3D(VGet(minPos.x, minPos.y, minPos.z), VGet(minPos.x, y, minPos.z), frameColor);
    DrawLine3D(VGet(maxPos.x, minPos.y, minPos.z), VGet(maxPos.x, y, minPos.z), frameColor);
    DrawLine3D(VGet(maxPos.x, minPos.y, maxPos.z), VGet(maxPos.x, y, maxPos.z), frameColor);
    DrawLine3D(VGet(minPos.x, minPos.y, maxPos.z), VGet(minPos.x, y, maxPos.z), frameColor);
}

void Block::DrawGoalFrame()
{
    //ゴールの金色の枠
    int frameColor = GetColor(255, 200, 0);
    float y = maxPos.y + 2.0f;

    //チェックポイントより太く見えるように5重に描く
    for (int i = 0; i < 5; i++)
    {
        float inset = 2.0f + i * 5.0f;

        VECTOR p1 = VGet(minPos.x + inset, y, minPos.z + inset);
        VECTOR p2 = VGet(maxPos.x - inset, y, minPos.z + inset);
        VECTOR p3 = VGet(maxPos.x - inset, y, maxPos.z - inset);
        VECTOR p4 = VGet(minPos.x + inset, y, maxPos.z - inset);

        DrawLine3D(p1, p2, frameColor);
        DrawLine3D(p2, p3, frameColor);
        DrawLine3D(p3, p4, frameColor);
        DrawLine3D(p4, p1, frameColor);
    }

    //四隅の縦の枠
    DrawLine3D(VGet(minPos.x, minPos.y, minPos.z), VGet(minPos.x, y, minPos.z), frameColor);
    DrawLine3D(VGet(maxPos.x, minPos.y, minPos.z), VGet(maxPos.x, y, minPos.z), frameColor);
    DrawLine3D(VGet(maxPos.x, minPos.y, maxPos.z), VGet(maxPos.x, y, maxPos.z), frameColor);
    DrawLine3D(VGet(minPos.x, minPos.y, maxPos.z), VGet(minPos.x, y, maxPos.z), frameColor);
}

void Block::Draw()
{
    if (topTexture != -1 && sideTexture != -1)
    {
        //画像を貼ったブロック
        DrawTexturedCube();
    }
    else
    {
        //画像がないときは今までの色
        int fillColor = isCheckpoint
            ? GetColor(45, 70, 55)
            : GetColor(0, 255, 0);

        DrawCube3D(
            minPos,
            maxPos,
            fillColor,
            GetColor(255, 255, 255),
            TRUE
        );
    }

    if (isCheckpoint)
    {
        DrawCheckpointFrame();
    }

    if (isGoal)
    {
        DrawGoalFrame();
    }
}

bool Block::CheckHit(VECTOR playerPos)
{
    //プレイヤーの頭と下
    float playerTop = playerPos.y + 130;
    float playerBottom = playerPos.y - 50;

    if (
        playerPos.x + 50 > minPos.x &&
        playerPos.x - 50 < maxPos.x &&
        playerPos.z + 50 > minPos.z &&
        playerPos.z - 50 < maxPos.z &&
        playerTop > minPos.y &&
        playerBottom < maxPos.y
        )
    {
        return true;
    }
    return false;
}

bool Block::CheckLanding(VECTOR playerPos, float oldY)
{
    float blockTop = maxPos.y;

    if (
        playerPos.x + 50 > minPos.x &&
        playerPos.x - 50 < maxPos.x &&
        playerPos.z + 50 > minPos.z &&
        playerPos.z - 50 < maxPos.z &&
        oldY - 50 > blockTop &&
        playerPos.y - 50 <= blockTop
        )
    {
        return true;
    }

    return false;
}

bool Block::CheckCeiling(VECTOR playerPos, float oldY)
{
    float blockBottom = minPos.y;

    if (
        playerPos.x + 49.9 > minPos.x &&
        playerPos.x - 49.9 < maxPos.x &&
        playerPos.z + 49.9 > minPos.z &&
        playerPos.z - 49.9 < maxPos.z &&
        oldY + 129.9 < blockBottom &&
        playerPos.y + 129.9 >= blockBottom
        )
    {
        return true;
    }

    return false;
}
