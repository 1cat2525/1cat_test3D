#include "Stage.h"

Stage::Stage()
{
    blockNum = 0;
}

void Stage::AddBlock(float centerX, float topY, float centerZ,
    float sizeX, float sizeZ, float thickness)
{
    if (blockNum >= BLOCK_MAX)
    {
        return;
    }

    blocks[blockNum].minPos = VGet(
        centerX - sizeX / 2.0f,
        topY - thickness,
        centerZ - sizeZ / 2.0f
    );

    blocks[blockNum].maxPos = VGet(
        centerX + sizeX / 2.0f,
        topY,
        centerZ + sizeZ / 2.0f
    );

    blockNum++;
}

void Stage::AddCheckpoint(float centerX, float topY, float centerZ,
    float sizeX, float sizeZ)
{
    AddBlock(centerX, topY, centerZ, sizeX, sizeZ);
    blocks[blockNum - 1].isCheckpoint = true;
}

//==================================================
// 動く壁を1行で置く
// 例: AddMovingWall(0, 800, -3050, 250, 2.5f);
//==================================================
void Stage::AddMovingWall(float x, float y, float z, float rangeX, float speed)
{
    if (movingWallNum >= GIMMICK_MAX)
    {
        return;
    }
    movingWalls[movingWallNum].Initialize(VGet(x, y, z), rangeX, speed);
    movingWallNum++;
}

//==================================================
// 動く足場を1行で置く
// 例: AddMovingPlatform(0, 900, -4250, 200, 200, 250, 2.0f);
// 上面の高さがyになる（AddBlockと同じ感覚）
//==================================================
void Stage::AddMovingPlatform(float x, float y, float z,
    float sizeX, float sizeZ, float rangeX, float speed)
{
    if (movingPlatformNum >= GIMMICK_MAX)
    {
        return;
    }
    movingPlatforms[movingPlatformNum].Initialize(
        VGet(x - sizeX / 2, y - 100, z - sizeZ / 2), //最小座標（厚さ100）
        VGet(x + sizeX / 2, y, z + sizeZ / 2),       //最大座標（上面はy）
        rangeX,
        speed
    );
    movingPlatformNum++;
}

//==================================================
// 動く壁と動く足場をまとめて更新する
//==================================================
void Stage::UpdateGimmicks(float deltaScale, Player& player)
{
    for (int i = 0; i < movingWallNum; i++)
    {
        movingWalls[i].Update(deltaScale);
        movingWalls[i].PushPlayer(player);
    }
    for (int i = 0; i < movingPlatformNum; i++)
    {
        movingPlatforms[i].Update(deltaScale, player);
    }
}

//==================================================
// 動く壁と動く足場をまとめて描く
//==================================================
void Stage::DrawGimmicks()
{
    for (int i = 0; i < movingWallNum; i++)
    {
        movingWalls[i].Draw();
    }
    for (int i = 0; i < movingPlatformNum; i++)
    {
        movingPlatforms[i].Draw();
    }
}

//==================================================
// 動く足場への着地判定をまとめてやる
//==================================================
void Stage::CheckPlatformLanding(Player& player, float oldY)
{
    for (int i = 0; i < movingPlatformNum; i++)
    {
        player.CheckLanding(movingPlatforms[i].GetBlock(), 1, oldY);

        //足場の上に立っていたら、接地状態にする
        //（体の幅±50まで含めて判定する）
        Block* platformBlock = movingPlatforms[i].GetBlock();
        if (player.pos.x + 50 > platformBlock->minPos.x &&
            player.pos.x - 50 < platformBlock->maxPos.x &&
            player.pos.z + 50 > platformBlock->minPos.z &&
            player.pos.z - 50 < platformBlock->maxPos.z &&
            player.pos.y > platformBlock->maxPos.y + 40 &&
            player.pos.y < platformBlock->maxPos.y + 60)
        {
            player.pos.y = platformBlock->maxPos.y + 50;
            player.onBlock = true;

            //重力でたまった落下の力をリセットする
            player.jumpPower = 0.0f;
            player.isJump = false;
        }
    }
}

void Stage::Initialize()
{
    blockNum = 0;
    movingWallNum = 0;
    movingPlatformNum = 0;

    AddMovingWall(0, 800, -3050, 250, 2.5f);
    AddMovingPlatform(0, 900, -4250, 200, 200, 250, 2.0f);
    AddMovingWall(650, 1700, -6600, 200, 2.5f);
    AddMovingPlatform(0, 1800, -7100, 200, 200, 200, 2.0f);

    //スタートと序盤（まっすぐ奥へ進みながら登る）
    AddBlock(0, -50, 0, 400, 400);          //スタート
    AddBlock(0, 100, -500, 300, 300);
    AddBlock(-200, 200, -900, 250, 250);
    AddBlock(200, 300, -1300, 250, 250);
    AddCheckpoint(0, 400, -1700);         //チェックポイント1

    //一本橋へ
    AddBlock(0, 500, -2050, 150, 150);
    AddBlock(0, 600, -2350, 150, 150);

    //細長い一本橋（高さ700、幅120、長さ1000）
    AddBlock(0, 700, -3050, 120, 1000);

    AddCheckpoint(0, 800, -3800);         //チェックポイント2（橋の後）

    //ここは動く足場が通るので、普通の足場は置かない
    //AddBlock(-300, 900, -4250, 250, 250);

    AddBlock(250, 1000, -4600, 250, 250);
    AddBlock(0, 1100, -4950);        
    AddBlock(0, 1200, -5350, 120, 120);
    AddBlock(0, 1300, -5700, 250, 250);   //ゴール

    //==================================================
    // ここから先は延長区間
    // ゴールだった足場（高さ1300）から右へ曲がって、
    // らせん状に登っていく
    // 高さは100ずつ上がる
    //==================================================

    //右へ曲がる
    AddBlock(350, 1400, -5900, 250, 250);
    AddBlock(650, 1500, -6200, 250, 250);

    //チェックポイント3
    AddCheckpoint(650, 1600, -6600, 300, 300);

    //奥へ回り込む
    AddBlock(350, 1700, -6950, 250, 250);
    //AddBlock(0, 1800, -7100, 250, 250);
    AddBlock(-400, 1900, -6950, 250, 250);
    AddBlock(-650, 2000, -6600, 250, 250);

    //チェックポイント4
    AddCheckpoint(-650, 2100, -6200, 300, 300);

    //内側をもう少し登る
    AddBlock(-350, 2200, -5900, 250, 250);
    AddBlock(0, 2300, -6100, 250, 250);
    AddBlock(300, 2400, -6400, 250, 250);

    //新しいゴール（真ん中、高さ2500）
    AddBlock(0, 2500, -6600, 350, 350);

    blocks[blockNum - 1].isGoal = true;
}

void Stage::Draw()
{
    for (int i = 0; i < blockNum; i++)
    {
        blocks[i].Draw();
    }
}

Block* Stage::GetBlocks()
{
    return blocks;
}

int Stage::GetBlockNum() const
{
    return blockNum;
}
