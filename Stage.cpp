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

void Stage::Initialize()
{
    blockNum = 0;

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
