#pragma once

#include "DxLib.h"
#include "Block.h"

//ステージの足場配置を担当するクラス
class Stage
{
public:

    Stage();

    //足場を配置する
    void Initialize();

    //足場を全部描く
    void Draw();

    //今までのコードが使えるように、足場の配列を渡す
    Block* GetBlocks();

    //足場の個数
    int GetBlockNum() const;

private:

    static const int BLOCK_MAX = 64;

    Block blocks[BLOCK_MAX];
    int blockNum;

    //足場を1つ置く
    void AddBlock(float centerX, float topY, float centerZ,
        float sizeX = 100.0f, float sizeZ = 100.0f, float thickness = 100.0f);

    //チェックポイント足場を1つ置く
    void AddCheckpoint(float centerX, float topY, float centerZ,
        float sizeX = 200.0f, float sizeZ = 200.0f);
};
