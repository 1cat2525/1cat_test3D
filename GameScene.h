#pragma once

#include "DxLib.h"
#include "Player.h"
#include "camera.h"
#include "Block.h"

//タイトル画面・プレイ中・クリア画面の切り替えを担当するクラス
class GameScene
{
public:

    //今どの画面か
    enum State
    {
        StateTitle,
        StatePlay,
        StateClear
    };

    //Updateの結果、main側でやること
    enum Action
    {
        ActionNone,   //何もしない
        ActionStart,  //タイトルから開始した
        ActionRetry   //クリアから最初に戻る
    };

    GameScene();

    //毎フレーム呼ぶ。Enterキーとタイマーの処理
    Action Update();

    //プレイ中かどうか
    bool IsPlaying() const;

    //タイトル画面かどうか
    bool IsTitle() const;

    //タイトル画面の文字を描く
    void DrawTitle();

    //クリア画面の文字を描く
    void DrawClear();

    //プレイ中のタイムと操作説明を描く
    void DrawHUD();

    //チェックポイントの文字を描く
    //timerは残り時間（floatなのはデルタタイム対応のため）
    void DrawCheckpointMessage(float checkpointMessageTimer);

    //ゴールに乗ったか調べる
    void CheckGoal(const Player& player, Block blocks[], int blockNum);

    //最初からやり直すためのリセット
    void ResetGame(
        Player& player,
        Camera& camera,
        Block blocks[],
        int blockNum,
        VECTOR& respawnPos,
        int& respawnBlockIndex,
        float& checkpointMessageTimer
    );

private:

    State state;

    //プレイ時間（フレーム数）
    int playTimer;

    //Enterキーの押しっぱなし防止
    bool oldEnter;

    //文字を画面中央に描く
    void DrawCenterText(int y, const char* text, int color, int fontSize);

    //半透明の黒い板を描く
    void DrawPanel();
};
