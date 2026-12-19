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

    AddBlock(300, 100, 0, 120, 120);       //1番
    AddBlock(300, 200, 300);               //2番
    AddBlock(0, 300, 300);                 //3番
    AddCheckpoint(-400, 400, 300);         //4番 チェックポイント
    AddBlock(-350, 500, 0);                //5番
    AddBlock(-350, 600, -300);             //6番
    AddBlock(0, 700, -300);                //7番
    AddCheckpoint(350, 800, -300);         //8番 チェックポイント
    AddBlock(150, 900, -150, 80, 80);      //9番
    AddBlock(-150, 1000, -150, 80, 80);    //10番
    AddBlock(-150, 1100, 150, 80, 80);     //11番
    AddBlock(200, 1200, 150, 160, 160);    //12番
    AddBlock(0, 1300, 0, 150, 150);        //13番 ゴール

    //最後に置いた足場がゴール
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
