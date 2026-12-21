#include "TitleScreen.h"
#include <cstring>

//==================================================
// 初期化
// 背景画像 Assets/Title/title_bg.png を読み込む
// 画像がなくても、グラデーションで描くので動く
//==================================================
void TitleScreen::Initialize()
{
    bgGraph = LoadGraph("Assets/Title/title.png");
}

//==================================================
// 文字を画面中央に描く（影付きで読みやすくする）
//==================================================
void TitleScreen::DrawCenterText(int y, const char* text, int color, int fontSize)
{
    SetFontSize(fontSize);
    int width = GetDrawStringWidth(text, (int)strlen(text));
    int x = 960 - width / 2;

    //影を少しずらして先に描く
    DrawString(x + 4, y + 4, text, GetColor(0, 60, 120));
    //本体
    DrawString(x, y, text, color);

    SetFontSize(16);
}

//==================================================
// タイトル画面を描く
// 画面は1920x1080。中央は (960, 540)
//==================================================
void TitleScreen::Draw()
{
    //--------------------------------------------------
    // 背景
    // 画像があれば画面いっぱいに、なければ青のグラデーション
    //--------------------------------------------------
    if (bgGraph != -1)
    {
        DrawExtendGraph(0, 0, 1920, 1080, bgGraph, TRUE);
    }
    else
    {
        for (int y = 0; y < 1080; y++)
        {
            int r = 90 + y * 110 / 1080;
            int g = 170 + y * 60 / 1080;
            DrawLine(0, y, 1920, y, GetColor(r, g, 255));
        }
    }

    //--------------------------------------------------
    // ロゴ
    //--------------------------------------------------
    DrawCenterText(240, "SKY CLIMB", GetColor(255, 255, 255), 160);
    DrawCenterText(440, "Climb the blocks and reach the goal!", GetColor(230, 245, 255), 36);

    //--------------------------------------------------
    // メニュー（点滅させる）
    //--------------------------------------------------
    if ((GetNowCount() / 500) % 2 == 0)
    {
        DrawCenterText(640, "PRESS ENTER", GetColor(255, 220, 0), 56);
    }

    //--------------------------------------------------
    // 操作説明（画面の下に小さく）
    //--------------------------------------------------
    DrawCenterText(940, "WASD : Move    Mouse : Camera    SPACE : Jump", GetColor(255, 255, 255), 30);
    DrawCenterText(990, "R : Return to checkpoint    ESC : Exit", GetColor(255, 255, 255), 30);
}
