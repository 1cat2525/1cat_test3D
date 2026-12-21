#include "GameScene.h"
#include <cstring>
#include <cstdio>

GameScene::GameScene()
{
    state = StateTitle;
    playTimer = 0;
    oldEnter = false;
}

//画面の状態を更新する
//deltaScaleはプレイ時間を正しく数えるために使う
GameScene::Action GameScene::Update(float deltaScale)
{
    //Enterキーを押した瞬間だけ反応させる
    bool enterNow = CheckHitKey(KEY_INPUT_RETURN) != 0;
    bool enterPressed = enterNow && !oldEnter;
    oldEnter = enterNow;

    if (state == StateTitle && enterPressed)
    {
        state = StatePlay;
        playTimer = 0;
        SetMousePoint(960, 540);
        return ActionStart;
    }

    if (state == StateClear && enterPressed)
    {
        state = StatePlay;
        SetMousePoint(960, 540);
        return ActionRetry;
    }

    if (state == StatePlay)
    {
        //プレイ時間を増やす。倍率を掛けることで、
        //遅いPCでもクリアタイムが正しくなる
        playTimer += deltaScale;
    }

    return ActionNone;
}

bool GameScene::IsPlaying() const
{
    return state == StatePlay;
}

bool GameScene::IsTitle() const
{
    return state == StateTitle;
}

void GameScene::DrawCenterText(int y, const char* text, int color, int fontSize)
{
    SetFontSize(fontSize);
    int width = GetDrawStringWidth(text, (int)strlen(text));
    DrawString(960 - width / 2, y, text, color);
    SetFontSize(16);
}

void GameScene::DrawPanel()
{
    SetDrawBlendMode(DX_BLENDMODE_ALPHA, 150);
    DrawBox(360, 220, 1560, 860, GetColor(0, 0, 0), TRUE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void GameScene::DrawTitle()
{
    DrawPanel();

    DrawCenterText(300, "SKY CLIMB", GetColor(255, 255, 255), 120);
    DrawCenterText(470, "Climb the blocks and reach the goal!", GetColor(200, 230, 255), 36);
    DrawCenterText(580, "WASD : Move    Mouse : Camera", GetColor(255, 255, 255), 32);
    DrawCenterText(630, "SPACE : Jump    R : Return to checkpoint", GetColor(255, 255, 255), 32);

    //点滅させる
    if ((GetNowCount() / 500) % 2 == 0)
    {
        DrawCenterText(720, "PRESS ENTER", GetColor(255, 220, 0), 48);
    }
}

void GameScene::DrawClear()
{
    DrawPanel();

    DrawCenterText(320, "CLEAR!", GetColor(255, 200, 0), 120);

    char timeText[64];
    sprintf_s(timeText, "TIME  %.1f", playTimer / 60.0f);
    DrawCenterText(500, timeText, GetColor(255, 255, 255), 48);

    if ((GetNowCount() / 500) % 2 == 0)
    {
        DrawCenterText(650, "PRESS ENTER TO RETRY", GetColor(255, 220, 0), 40);
    }
}

void GameScene::DrawHUD()
{
    if (state != StatePlay)
    {
        return;
    }

    SetFontSize(28);
    DrawFormatString(1700, 20, GetColor(255, 255, 255), "TIME %.1f", playTimer / 60.0f);
    SetFontSize(20);
    DrawString(20, 1040, "WASD: Move  SPACE: Jump  R: Return", GetColor(255, 255, 255));
    SetFontSize(16);
}

void GameScene::CheckGoal(const Player& player, Block blocks[], int blockNum)
{
    if (state != StatePlay || !player.onBlock)
    {
        return;
    }

    for (int i = 0; i < blockNum; i++)
    {
        if (blocks[i].isGoal &&
            player.pos.x + 50 > blocks[i].minPos.x &&
            player.pos.x - 50 < blocks[i].maxPos.x &&
            player.pos.z + 50 > blocks[i].minPos.z &&
            player.pos.z - 50 < blocks[i].maxPos.z &&
            player.pos.y >= blocks[i].maxPos.y + 49.0f &&
            player.pos.y <= blocks[i].maxPos.y + 51.0f)
        {
            state = StateClear;
            return;
        }
    }
}

void GameScene::ResetGame(
    Player& player,
    Camera& camera,
    Block blocks[],
    int blockNum,
    VECTOR& respawnPos,
    int& respawnBlockIndex,
    float& checkpointMessageTimer
)
{
    player.pos = VGet(0, 0, 0);
    player.jumpPower = 0.0f;
    player.isJump = false;
    player.onBlock = true;

    respawnPos = VGet(0, 0, 0);
    respawnBlockIndex = -1;
    checkpointMessageTimer = 0;

    for (int i = 0; i < blockNum; i++)
    {
        blocks[i].isActiveCheckpoint = false;
    }

    playTimer = 0;

    camera.angleX = 0.0f;
    camera.angleY = DX_PI_F;

    //リトライ時も開始時と同じ向きにする
    player.playerAngle = DX_PI_F;
    player.targetAngle = DX_PI_F;


    SetMousePoint(960, 540);
}

//チェックポイントの文字を描く
//timerは残り時間（floatなのはデルタタイム対応のため）
void GameScene::DrawCheckpointMessage(float checkpointMessageTimer)
{
    //残り時間が0以下なら何も描かない
    if (checkpointMessageTimer <= 0)
    {
        return;
    }

    const char* text = "CHECKPOINT!";

    //画面中央より右寄り
    int centerX = 1280;
    int y = 470;

    SetFontSize(72);
    int width = GetDrawStringWidth(text, (int)strlen(text));
    int x = centerX - width / 2;

    //文字の後ろに半透明の黒い板
    SetDrawBlendMode(DX_BLENDMODE_ALPHA, 140);
    DrawBox(x - 30, y - 20, x + width + 30, y + 95, GetColor(0, 0, 0), TRUE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

    //影
    DrawString(x + 4, y + 4, text, GetColor(0, 80, 40));

    //本体
    DrawString(x, y, text, GetColor(0, 255, 100));

    SetFontSize(16);
}
