#include "MovingWall.h"

void MovingWall::Initialize(VECTOR center_, float rangeX_, float speed_)
{
    center = center_;
    startX = center_.x;
    rangeX = rangeX_;
    speed = speed_;
    direction = 1;
}

//==================================================
// •Ç‚ð¶‰E‚É“®‚©‚·
// deltaScale‚ðŠ|‚¯‚é‚±‚Æ‚ÅA’x‚¢PC‚Å‚à•Ç‚Ì‘¬‚³‚ª•Ï‚í‚ç‚È‚¢
//==================================================
void MovingWall::Update(float deltaScale)
{
    //•Ç‚ðˆÚ“®‚³‚¹‚é
    //deltaScale‚ðŠ|‚¯‚é‚±‚Æ‚ÅA’x‚¢PC‚Å‚à•Ç‚Ì‘¬‚³‚ª•Ï‚í‚ç‚È‚¢
    center.x += speed * direction * deltaScale;

    if (center.x > startX + rangeX)
    {
        center.x = startX + rangeX;
        direction = -1;
    }
    if (center.x < startX - rangeX)
    {
        center.x = startX - rangeX;
        direction = 1;
    }
}

void MovingWall::Draw()
{
    VECTOR minPos = VGet(center.x - size.x / 2, center.y - size.y / 2, center.z - size.z / 2);
    VECTOR maxPos = VGet(center.x + size.x / 2, center.y + size.y / 2, center.z + size.z / 2);

    //Ô‚¢•Ç
    DrawCube3D(minPos, maxPos, GetColor(220, 60, 60), GetColor(120, 20, 20), TRUE);

    //‰©F‚¢˜g‚Å–Ú—§‚½‚¹‚é
    DrawLine3D(VGet(minPos.x, minPos.y, minPos.z), VGet(maxPos.x, minPos.y, minPos.z), GetColor(255, 220, 0));
    DrawLine3D(VGet(minPos.x, maxPos.y, minPos.z), VGet(maxPos.x, maxPos.y, minPos.z), GetColor(255, 220, 0));
    DrawLine3D(VGet(minPos.x, minPos.y, maxPos.z), VGet(maxPos.x, minPos.y, maxPos.z), GetColor(255, 220, 0));
    DrawLine3D(VGet(minPos.x, maxPos.y, maxPos.z), VGet(maxPos.x, maxPos.y, maxPos.z), GetColor(255, 220, 0));
}

void MovingWall::PushPlayer(Player& player)
{
    VECTOR minPos = VGet(center.x - size.x / 2, center.y - size.y / 2, center.z - size.z / 2);
    VECTOR maxPos = VGet(center.x + size.x / 2, center.y + size.y / 2, center.z + size.z / 2);

    //ƒvƒŒƒCƒ„[‚Ì“–‚½‚è”»’èi‰¡}50A‰º-50Aã+130j
    bool hitX = player.pos.x + 50 > minPos.x && player.pos.x - 50 < maxPos.x;
    bool hitY = player.pos.y + 130 > minPos.y && player.pos.y - 50 < maxPos.y;
    bool hitZ = player.pos.z + 50 > minPos.z && player.pos.z - 50 < maxPos.z;

    if (hitX && hitY && hitZ)
    {
        //•Ç‚ª“®‚¢‚Ä‚¢‚é•ûŒü‚Ö‰Ÿ‚µo‚·
        if (direction > 0)
        {
            player.pos.x = maxPos.x + 50;
        }
        else
        {
            player.pos.x = minPos.x - 50;
        }
    }
}
