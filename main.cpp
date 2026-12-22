#include "DxLib.h"
#include "camera.h"
#include "Physics.h"
#include "FpsControll.h"
#include "Block.h"
#include "Player.h"
#include "AnimationManager.h"
#include "SkyDome.h"
#include "GameScene.h"
#include "Stage.h"
#include "MovingWall.h"
#include "MovingPlatform.h"
#include "TitleScreen.h"
#include "SoundManager.h"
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

    //ステージを作る
    Stage stage;
    stage.Initialize();

    //動く壁
    MovingWall movingWall;
    movingWall.Initialize(VGet(0, 800, -3050), 250, 2.5f);

    //==================================================
    // 動く足場を作る
    // 一本橋の後のチェックポイント（高さ800）の次に置く
    // 左右に往復するので、乗って右へ運ばれてから
    // 高さ1000の足場へ跳ぶ
    //==================================================
    MovingPlatform movingPlatform;
    movingPlatform.Initialize(
        VGet(-100, 800, -4350), //足場の最小座標
        VGet(100, 900, -4150),  //足場の最大座標（上面は高さ900）
        250,                    //左右に動く範囲（中心Xが-250から250まで）
        2.0f                    //速さ
    );

    //==================================================
    // 動く足場2（延長区間・高さ1800）
    // 左右に往復する。乗って運ばれて次の足場へ
    //==================================================
    MovingPlatform movingPlatform2;
    movingPlatform2.Initialize(
        VGet(-100, 1700, -7200), //足場の最小座標
        VGet(100, 1800, -7000),  //足場の最大座標（上面は高さ1800）
        200,                     //左右に動く範囲
        2.0f                     //速さ
    );

    //==================================================
    // 動く壁2（延長区間・高さ2300の足場）
    // 左右に動いて、乗っているプレイヤーを押し出す
    //==================================================
    MovingWall movingWall2;
    movingWall2.Initialize(VGet(650, 1700, -6600), 200, 2.5f);

    //今までのコードがそのまま使えるように名前を合わせておく
    Block* blocks = stage.GetBlocks();
    int BLOCK_NUM = stage.GetBlockNum();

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

    //チェックポイント文字を表示する残り時間
    //120は「60FPSで約2秒」という意味
    //floatにするのは、デルタタイムの倍率で少しずつ減らすため
    float checkpointMessageTimer = 0;

    //タイトル／クリア画面の担当
    GameScene gameScene;

    //タイトル画面の担当
    TitleScreen titleScreen;
    titleScreen.Initialize();

    //効果音とBGMの担当
    SoundManager sound;
    sound.Initialize();
    sound.PlayBgm();

    //ゴール音を1回だけ鳴らすための印
    bool goalSoundPlayed = false;

    //足音の間隔を数えるタイマー
    float stepTimer = 0.0f;

    //==========================================
    //メインループ
    //==========================================
    
    

    //タイトル画面用にカメラを1回だけ合わせておく
    camera.Update(player.pos);

    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
    {
        //==================================================
        // デルタタイムの倍率を取得する
        // 60FPSなら1.0、遅いPCでは大きくなる
        // この倍率を移動やジャンプに掛けることで、
        // PCの速さに関係なく同じ速さで動くようになる
        //==================================================
        float deltaScale = FpsControll_GetDeltaScale();

        player.onBlock = false;

        //移動前の位置を保存
        VECTOR oldPos = player.pos;

        //前のフレームの描画を消す
        ClearDrawScreen();

        //画面の状態を更新する（deltaScaleを渡す）
        if (gameScene.Update(deltaScale) == GameScene::ActionRetry)
        {
            gameScene.ResetGame(player, camera, blocks, BLOCK_NUM,
                respawnPos, respawnBlockIndex, checkpointMessageTimer);

            goalSoundPlayed = false;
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
                titleScreen.Draw();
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


    //==================================================
    // プレイヤー移動
    // キーを押している方向だけ移動する
    // （条件がないと4方向全部が実行されて打ち消し合ってしまう）
    //==================================================

        //Wキー：前に進む
        if (CheckHitKey(KEY_INPUT_W))
        {
            player.MoveForward(camera.angleY, blocks, BLOCK_NUM, deltaScale);
        }

        //Aキー：左に進む
        if (CheckHitKey(KEY_INPUT_A))
        {
            player.MoveLeft(camera.angleY, blocks, BLOCK_NUM, deltaScale);
        }

        //Sキー：後ろに進む
        if (CheckHitKey(KEY_INPUT_S))
        {
            player.MoveBack(camera.angleY, blocks, BLOCK_NUM, deltaScale);
        }

        //Dキー：右に進む
        if (CheckHitKey(KEY_INPUT_D))
        {
            player.MoveRight(camera.angleY, blocks, BLOCK_NUM, deltaScale);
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

        //ジャンプの上下移動（deltaScaleを渡す）
        player.UpdateJump(deltaScale);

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

        //動く足場にも着地できるようにする
        //（足場はblocksの配列に入っていないので、別に判定する）
        player.CheckLanding(movingPlatform.GetBlock(), 1, oldY);

        //動く足場の上に立っていたら、接地状態にする
        //（これがないと足場の上でジャンプできない）
        Block* platformBlock = movingPlatform.GetBlock();

        //体の幅（±50）まで含めて判定する
        //（中心だけで見ると、端に立ったときに落ちてしまう）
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
            //（これがないと、乗っている間に落下速度が増え続けて、少ししたら足場をすり抜けて落ちてしまう）
            player.jumpPower = 0.0f;
            player.isJump = false;
        }

        //動く足場2にも着地できるようにする
        player.CheckLanding(movingPlatform2.GetBlock(), 1, oldY);

        //動く足場2の上に立っていたら、接地状態にする
        Block* platformBlock2 = movingPlatform2.GetBlock();
        if (player.pos.x + 50 > platformBlock2->minPos.x &&
            player.pos.x - 50 < platformBlock2->maxPos.x &&
            player.pos.z + 50 > platformBlock2->minPos.z &&
            player.pos.z - 50 < platformBlock2->maxPos.z &&
            player.pos.y > platformBlock2->maxPos.y + 40 &&
            player.pos.y < platformBlock2->maxPos.y + 60)
        {
            player.pos.y = platformBlock2->maxPos.y + 50;
            player.onBlock = true;
            player.jumpPower = 0.0f;
            player.isJump = false;
        }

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

        //クリア画面になった瞬間に、ゴール音を1回だけ鳴らす
        if (!gameScene.IsPlaying() && !gameScene.IsTitle() && !goalSoundPlayed)
        {
            sound.PlayGoal();
            goalSoundPlayed = true;
        }

        //チェックポイントに戻る（Rキー、または落ちすぎたとき自動）
        static bool oldR = false;

        bool rNow =
            CheckHitKey(KEY_INPUT_R) != 0;

        bool fallTooFar =
            (respawnBlockIndex != -1 &&
                player.pos.y < blocks[respawnBlockIndex].maxPos.y - 250.0f) ||
            player.pos.y < -200.0f;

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
            gameScene.DrawCheckpointMessage(checkpointMessageTimer);
            
            //残り時間を減らす。倍率を掛けることで、
            //遅いPCでも約2秒で消える
            checkpointMessageTimer -= deltaScale;
        }

        //動く壁と動く足場をまとめて更新する
        stage.UpdateGimmicks(deltaScale, player);

        //延長区間のギミックを更新する
        movingPlatform2.Update(deltaScale, player);
        movingWall2.Update(deltaScale);
        movingWall2.PushPlayer(player);

        //歩いている間、一定間隔で足音を鳴らす
        //WASDのどれかを押していて、足場の上にいるときだけ
        if ((CheckHitKey(KEY_INPUT_W) || CheckHitKey(KEY_INPUT_A) ||
            CheckHitKey(KEY_INPUT_S) || CheckHitKey(KEY_INPUT_D)) &&
            player.onBlock)
        {
            stepTimer -= deltaScale;

            //20フレーム（約0.33秒）ごとに1回鳴らす
            if (stepTimer <= 0.0f)
            {
                sound.PlayStep();
                stepTimer = 20.0f;
            }
        }
        else
        {
            stepTimer = 0.0f;
        }

        //動く足場を更新する（乗っているプレイヤーも一緒に運ぶ）
        movingPlatform.Update(deltaScale, player);

        movingWall.PushPlayer(player);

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

                //ジャンプ音を鳴らす
                sound.PlayJump();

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

        //アニメーションを進める（deltaScaleを渡す）
        player.UpdateAnimation(deltaScale);

        //動く壁
        movingWall.Draw();

        //延長区間のギミックを描く
        movingPlatform2.Draw();
        movingWall2.Draw();

        //動く足場を描く
        movingPlatform.Draw();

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

