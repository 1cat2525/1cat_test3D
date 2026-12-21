#pragma once
#include "DxLib.h"

//==================================================
// タイトル画面
// ゲーム画面とは分けて、背景画像＋ロゴ＋メニューを描く
//==================================================
class TitleScreen
{
public:
    //背景画像を読み込む（最初に1回だけ呼ぶ）
    void Initialize();

    //タイトル画面を描く（タイトル中、毎フレーム呼ぶ）
    void Draw();

private:
    //背景画像のハンドル（読み込めなかったら-1）
    int bgGraph = -1;

    //文字を画面中央に描く（影付き）
    void DrawCenterText(int y, const char* text, int color, int fontSize);
};
