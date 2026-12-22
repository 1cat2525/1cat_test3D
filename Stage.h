#pragma once

#include "DxLib.h"
#include "Block.h"
#include "MovingWall.h"
#include "MovingPlatform.h"
#include "Player.h"

//ステージの足場配置を担当するクラス
class Stage
{
public:

    Stage();

    //足場を配置する
    void Initialize();

    //足場を全部描く
    void Draw();

    //動く壁と動く足場をまとめて更新する
    void UpdateGimmicks(float deltaScale, Player& player);

    //動く壁と動く足場をまとめて描く
    void DrawGimmicks();

    //動く足場への着地判定をまとめてやる
    void CheckPlatformLanding(Player& player, float oldY);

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

    //動く壁を1行で置く（中心の場所、左右に動く範囲、速さ）
    void AddMovingWall(float x, float y, float z, float rangeX, float speed);

    //動く足場を1行で置く（中心X、上面の高さ、中心Z、大きさ、左右に動く範囲、速さ）
    void AddMovingPlatform(float x, float y, float z,
        float sizeX, float sizeZ, float rangeX, float speed);

    //動く壁と動く足場の置き場所（最大8個ずつ）
    static const int GIMMICK_MAX = 8;
    MovingWall movingWalls[GIMMICK_MAX];
    int movingWallNum = 0;
    MovingPlatform movingPlatforms[GIMMICK_MAX];
    int movingPlatformNum = 0;
};
