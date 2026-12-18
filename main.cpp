#include "DxLib.h"
#include "camera.h"
#include "Physics.h"
#include "FpsControll.h"
#include "Block.h"
#include "Player.h"
#include "AnimationManager.h"
#include "SkyDome.h"
#include "GameScene.h"
#include <cmath>

//Windowsアプリの開始地点
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    //ウィンドウモードで起動
    //TRUE = フルスクリーンではなくウィンドウ表示
    //FALSE = フルスクリーン表示
    ChangeWindowMode(FALSE);

    //高画質にするやつ！
    //でもこれやったらマウス勝手に動くんだよね
    SetGraphMode(1920, 1080, 32);
    
    // DXライブラリの初期化
    // 失敗したら終了
    if (DxLib_Init() == -1)
    {
        return -1;
    }

    //Zバッファ使用
    SetUseZBuffer3D(TRUE);

    //Zバッファ書き込み
    SetWriteZBuffer3D(TRUE);

    SetMouseDispFlag(FALSE);

    SetMousePoint(960, 540);

    FpsControll_Initialize();

    //キューブ、プレイヤーの中心座標
    Player player;

    //Playerの初期化
    player.Initialize();

    //Cameraクラスからカメラという実体を作っている
    Camera camera;

    //スカイドーム
    SkyDome skyDome;
    skyDome.Initialize();

    //ブロックの画像を読み込む
    Block::InitializeTexture();

    //ブロックは最大64個まで置ける
    const int BLOCK_MAX = 64;
    Block blocks[BLOCK_MAX];

    //今置いてあるブロックの数（AddBlockで増えていく）
    int BLOCK_NUM = 0;

    //足場を置く関数
    //centerX, centerZ : 中心の場所
    //topY             : 上面の高さ（ここに乗る）
    //sizeX, sizeZ     : 横と奥行きの大きさ（省略すると100）
    //thickness        : ブロックの厚み（省略すると100）
    auto AddBlock = [&](
        float centerX,
        float topY,
        float centerZ,
        float sizeX = 100.0f,
        float sizeZ = 100.0f,
        float thickness = 100.0f
        )
        {
            if (BLOCK_NUM >= BLOCK_MAX)
            {
                return;
            }

            blocks[BLOCK_NUM].minPos = VGet(
                centerX - sizeX / 2.0f,
                topY - thickness,
                centerZ - sizeZ / 2.0f
            );

            blocks[BLOCK_NUM].maxPos = VGet(
                centerX + sizeX / 2.0f,
                topY,
                centerZ + sizeZ / 2.0f
            );

            BLOCK_NUM++;
        };

    //チェックポイント足場を置く関数
    //AddBlockと同じ書き方で、緑の枠が付く
    auto AddCheckpoint = [&](
        float centerX,
        float topY,
        float centerZ,
        float sizeX = 200.0f,
        float sizeZ = 200.0f
        )
        {
            AddBlock(centerX, topY, centerZ, sizeX, sizeZ);

            //今置いた足場をチェックポイントにする
            blocks[BLOCK_NUM - 1].isCheckpoint = true;
        };

    //ここから下がステージ、コース作り。1行で足場が1つ置ける
    AddBlock(300, 100, 0, 120, 120);  // 1番
    AddBlock(300, 200, 300);              // 2番
    AddBlock(0, 300, 300);              // 3番
    AddCheckpoint(-400, 400, 300);              // 4番 チェックポイント
    AddBlock(-350, 500, 0);              // 5番
    AddBlock(-350, 600, -300);              // 6番
    AddBlock(0, 700, -300);              // 7番
    AddCheckpoint(350, 800, -300);              // 8番 チェックポイント
    AddBlock(150, 900, -150, 80, 80);  // 9番
    AddBlock(-150, 1000, -150, 80, 80);  // 10番
    AddBlock(-150, 1100, 150, 80, 80);  // 11番
    AddCheckpoint(200, 1200, 150, 160, 160);  // 12番 チェックポイント
    AddBlock(0, 1300, 0, 150, 150);  // 13番 ゴール

    //最後に置いた足場がゴールって意味
    blocks[BLOCK_NUM - 1].isGoal = true;
    

    //ライト計算を無効にする
    SetUseLighting(FALSE);

    AnimationManager anim;

    //アニメーション初期化
    anim.Initialize();

    //Tポーズ　モデル
    player.LoadModel(
        "Assets/Player/T-Pose.mv1"
    );

    //アイドルモデル
    int idleAnim =
        MV1LoadModel(
            "Assets/Player/idle.mv1"
        );

    //ランモデル
    int runAnim =
        MV1LoadModel(
            "Assets/Player/run.mv1"
        );

    //ジャンプアニメーション
    int jumpAnim = MV1LoadModel(
        "Assets/Player/junp.mv1"
    );

    player.SetAnimation(idleAnim);

    //復活地点（最初はスタート）
    VECTOR respawnPos = VGet(0, 0, 0);

    //今有効なチェックポイントの番号（-1 = まだ踏んでいない）
    int respawnBlockIndex = -1;

    //「CHECKPOINT!」を表示する時間
    int checkpointMessageTimer = 0;

    //タイトル／クリア画面の担当
    GameScene gameScene;

    ////アイドル状態の時
    //anim.SetAnimation(0);

    ////移動してるとき
    //anim.SetAnimation(1);

    //==========================================
    //メインループ
    //==========================================
    
    //タイトル画面用にカメラを1回だけ合わせておく
    camera.Update(player.pos);

    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
    {
        player.onBlock = false;

        //移動前の位置を保存
        VECTOR oldPos = player.pos;

        //前のフレームの描画を消す
        ClearDrawScreen();

        //画面の切り替え（タイトル／プレイ／クリア）
        if (gameScene.Update() == GameScene::ActionRetry)
        {
            gameScene.ResetGame(player, camera, blocks, BLOCK_NUM,
                respawnPos, respawnBlockIndex, checkpointMessageTimer);
        }

        if (!gameScene.IsPlaying())
        {
            //背景の3D画面
            skyDome.Draw(player.pos);
            for (int i = 0; i < BLOCK_NUM; i++)
            {
                blocks[i].Draw();
            }
            player.Draw();

            if (gameScene.IsTitle())
            {
                gameScene.DrawTitle();
            }
            else
            {
                gameScene.DrawClear();
            }

            ScreenFlip();
            FpsControll_Wait();
            continue;
        }

        // --------------------------------------
        // 2D文字を表示
        // 3Dが映らなくてもDXLibが動いているか確認できる
        // --------------------------------------
        //DrawString(
        //    100,                      // X座標
        //    100,                      // Y座標
        //    "HELLO",                  // 表示する文字
        //    GetColor(255, 255, 255)   // 白色
        //);

        //--------------------------------------
        //カメラの設定
        //--------------------------------------
        camera.Update(player.pos);

        //スカイドームを描く（足場より先に描く）
        skyDome.Draw(player.pos);

        //--------------------------------------
        //3Dキューブを描画
        //--------------------------------------

        //DrawCube3D(

        //    // キューブの左下奥の座標
        //    VGet(-50, -50, -50),

        //    // キューブの右上手前の座標
        //    VGet(50, 50, 50),

        //    // 面の色
        //    GetColor(0, 255, 0),

        //    // 枠線の色
        //    GetColor(255, 255, 255),

        //    // FALSE = ワイヤーフレーム
        //    // TRUE  = 塗りつぶし
        //    TRUE
        //);

        //用意した配列のブロックの自動描写
        for (int i = 0; i < BLOCK_NUM; i++)
        {
            blocks[i].Draw();
        }

        /*
        //モデル関連
        int currentModel =
            anim.GetCurrentModel();

        MV1SetPosition(
            currentModel,
            player.modelPos
        );

        MV1SetRotationXYZ(
            currentModel,
            VGet(
                0,
                player.playerAngle + DX_PI_F,
                0
            )
        );

        MV1DrawModel(
            currentModel
        );
        */


        //--------------------------------------
        //キー入力と移動
        //--------------------------------------
        //Wキーで前
        if (CheckHitKey(KEY_INPUT_W))
        {
            player.MoveForward(
                camera.angleY,
                blocks,
                BLOCK_NUM
            );
        }

        //Aキーで左
        if (CheckHitKey(KEY_INPUT_A))
        {
            player.MoveLeft(
                camera.angleY,
                blocks,
                BLOCK_NUM
            );
        }

        //Sキーで後ろ
        if (CheckHitKey(KEY_INPUT_S))
        {
            player.MoveBack(
                camera.angleY,
                blocks,
                BLOCK_NUM
            );
        }

        //Dキーで右
        if (CheckHitKey(KEY_INPUT_D))
        {
            player.MoveRight(
                camera.angleY,
                blocks,
                BLOCK_NUM
            );
        }

        //11/10に追加
        float moveDirX =
            player.pos.x - oldPos.x;

        float moveDirZ =
            player.pos.z - oldPos.z;

        
        //==========================================
        //プレイヤーのアニメーション切り替え
        //==========================================

        //ジャンプアニメーションを再生していない場合
        if (!player.isJumpAnimation)
        {
            //プレイヤーが移動しているか判定
            if (
                fabsf(moveDirX) > 0.01f ||
                fabsf(moveDirZ) > 0.01f
                )
            {
                //移動中はRunアニメーション
                player.SetAnimation(runAnim);
            }
            else
            {
                //停止中はIdleアニメーション
                player.SetAnimation(idleAnim);
            }
        }
        

        /*
        //モデルの読み込み？
        if (
            fabsf(moveDirX) > 0.01f ||
            fabsf(moveDirZ) > 0.01f
            )
        {
            anim.SetAnimation(1);
        }
        else
        {
            anim.SetAnimation(0);
        }
        */

        if (
            fabsf(moveDirX) > 0.01f ||
            fabsf(moveDirZ) > 0.01f
            )
        {
            player.targetAngle =
                atan2f(
                    moveDirX,
                    moveDirZ
                );
        }

        //ジャンプ中の処理　
        //y座標の保存
        float oldY = player.pos.y;

        //ジャンプの呼び出し
        player.UpdateJump();

        //天井判定
        player.CheckCeiling(
            blocks,
            BLOCK_NUM,
            oldY
        );

        //右キューブ当たり判定
        //右ブロックの上にいるか
        //if (
        //    player.pos.x + 50 > block.minPos.x &&
        //    player.pos.x - 50 < block.maxPos.x &&
        //    player.pos.z + 50 > block.minPos.z &&
        //    player.pos.z - 50 < block.maxPos.z
        //    )
        //{aaaaaaaa
        //    //上から落ちてきたか
        //    if (oldY - 50 > 50 &&
        //        player.pos.y - 50 <= 50)
        //    {
        //        player.pos.y = 100;

        //        player.jumpPower = 0.0f;

        //        player.isJump = false;

        //        player.onBlock = true;
        //    }
        //}

        //ブロックの上に立っている
        player.CheckLanding(
            blocks,
            BLOCK_NUM,
            oldY
        );

        //ブロックの上に立っている判定。
        //ブロックの上に乗ってもすり抜けない
        for (int i = 0; i < BLOCK_NUM; i++)
        {
            if (
                player.pos.x + 50 > blocks[i].minPos.x &&
                player.pos.x - 50 < blocks[i].maxPos.x &&
                player.pos.z + 50 > blocks[i].minPos.z &&
                player.pos.z - 50 < blocks[i].maxPos.z &&
                player.pos.y <= blocks[i].maxPos.y + 50 &&
                player.pos.y >= blocks[i].maxPos.y + 45
                )
            {
                player.pos.y = blocks[i].maxPos.y + 50;

                player.jumpPower = 0.0f;

                player.onBlock = true;

                player.isJump = false;

                //チェックポイント足場に乗ったら復活地点を更新する
                if (blocks[i].isCheckpoint &&
                    respawnBlockIndex != i)
                {
                    //前のチェックポイントを無効にする
                    if (respawnBlockIndex != -1)
                    {
                        blocks[respawnBlockIndex].isActiveCheckpoint = false;
                    }

                    respawnBlockIndex = i;
                    blocks[i].isActiveCheckpoint = true;

                    //復活地点は足場の真ん中
                    respawnPos = VGet(
                        (blocks[i].minPos.x + blocks[i].maxPos.x) / 2.0f,
                        blocks[i].maxPos.y + 50.0f,
                        (blocks[i].minPos.z + blocks[i].maxPos.z) / 2.0f
                    );

                    checkpointMessageTimer = 120;
                }
            }
        }

        //==========================================
        //着地したらジャンプアニメーション終了
        //==========================================

        //地面またはブロックの上にいるか
        bool isGrounded =
            player.pos.y <= 0.0f ||
            player.onBlock;

        //着地していて、ジャンプアニメーション中なら
        if (isGrounded && player.isJumpAnimation)
        {
            //ジャンプアニメーションを終了
            player.SetJumpAnimation(false);
        }

        //ゴールに乗ったらクリア
        gameScene.CheckGoal(player, blocks, BLOCK_NUM);

        //チェックポイントに戻る（Rキー、または落ちすぎたとき自動）
        static bool oldR = false;

        bool rNow =
            CheckHitKey(KEY_INPUT_R) != 0;

        bool fallTooFar =
            respawnBlockIndex != -1 &&
            player.pos.y < blocks[respawnBlockIndex].maxPos.y - 250.0f;

        if ((rNow && !oldR) || fallTooFar)
        {
            player.pos = respawnPos;
            player.jumpPower = 0.0f;
            player.isJump = false;
            player.onBlock = true;

            //ジャンプアニメーションを止めてIdleに戻す
            player.SetJumpAnimation(false);
            player.SetAnimation(idleAnim);
        }

        oldR = rNow;

        //チェックポイントを踏んだら文字を出す
        if (checkpointMessageTimer > 0)
        {
            DrawString(
                550,
                80,
                "CHECKPOINT!",
                GetColor(0, 255, 100)
            );

            checkpointMessageTimer--;
        }

        //Spaceキーが押された瞬間だけジャンプする
        static bool oldSpace = false;

        bool spaceNow =
            CheckHitKey(KEY_INPUT_SPACE) != 0;

        if (spaceNow && !oldSpace)
        {
            //地面かブロックの上にいる場合
            if (player.pos.y == 0.0f || player.onBlock)
            {
                //ジャンプ開始
                player.Jump();

                //ジャンプアニメーションを設定
                player.SetJumpAnimation(true);
                player.SetAnimation(jumpAnim);
            }
        }

        //今回のSpaceキー状態を保存
        oldSpace = spaceNow;

        //プレイヤーの向きを更新
        player.UpdateRotation();

        //モデルの位置を更新
        player.UpdateModelPosition();

        //アニメーションを更新
        player.UpdateAnimation();

        //プレイヤーを描画
        player.Draw();

        //デバッグ、座標の表示とか
        /*DrawFormatString(
            10,
            30,
            GetColor(255, 255, 255),
            "X=%.1f Y=%.1f Z=%.1f",
            player.pos.x,
            player.pos.y,
            player.pos.z
        );*/

        /*
        DrawFormatString(
            10,
            50,
            GetColor(255, 255, 255),
            "oldY=%.1f",
            oldY
        );

        DrawFormatString(
            10,
            70,
            GetColor(255, 255, 255),
            "jump=%.1f",
            player.jumpPower
        );*/

        gameScene.DrawHUD();

        // --------------------------------------
        // 描画内容を画面に反映
        // --------------------------------------
        ScreenFlip();

        FpsControll_Wait();
    }

    //DXライブラリ終了
    DxLib_End();

    return 0;
}

