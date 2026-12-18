#include "SkyDome.h"
#include <cmath>

void SkyDome::Initialize()
{
    //空の色（スカイドームの外側が見えたときの保険）
    SetBackgroundColor(135, 200, 235);

    //カメラから10000先まで描画する
    //（スカイドームの半径6000が消えないように）
    SetCameraNearFar(10.0f, 10000.0f);

    //空の画像を読み込む
    //（ファイルがなければ-1になって、グラデーションの空になる）
    skyGraph = LoadGraph("Assets/Sky/sky.png");
}

COLOR_U8 SkyDome::GetSkyColor(float heightRate)
{
    int r, g, b;

    if (heightRate >= 0.0f)
    {
        //地平線（薄い青）から天頂（濃い青）へ
        r = (int)(190 - 120 * heightRate);
        g = (int)(225 - 85 * heightRate);
        b = (int)(245 - 25 * heightRate);
    }
    else
    {
        //地平線から下は少し落ち着いた色
        r = (int)(190 + 30 * heightRate);
        g = (int)(225 + 25 * heightRate);
        b = (int)(245 + 20 * heightRate);
    }

    return GetColorU8(r, g, b, 255);
}

VERTEX3D SkyDome::MakeVertex(
    VECTOR center,
    float angleY,
    float angleX
)
{
    VERTEX3D v;

    v.pos = VGet(
        center.x + cosf(angleX) * sinf(angleY) * radius,
        center.y + sinf(angleX) * radius,
        center.z + cosf(angleX) * cosf(angleY) * radius
    );

    v.norm = VGet(0.0f, 1.0f, 0.0f);

    //画像があるときは白（画像の色そのまま）、
    //ないときはグラデーションの色
    v.dif = (skyGraph != -1)
        ? GetColorU8(255, 255, 255, 255)
        : GetSkyColor(sinf(angleX));

    v.spc = GetColorU8(0, 0, 0, 0);

    //画像のどの部分を貼るか（UV座標）
    //u: 横方向 0.0〜1.0で一周、v: 上が0.0、下が1.0
    v.u = angleY / DX_TWO_PI_F;
    v.v = 0.5f - angleX / DX_PI_F;
    v.su = 0.0f;
    v.sv = 0.0f;

    return v;
}

void SkyDome::Draw(VECTOR center)
{
    //三角形の頂点（36 x 18 x 2個の三角形 x 3頂点）
    static VERTEX3D vertex[SEGMENTS * RINGS * 2 * 3];
    int vertexNum = 0;

    for (int ring = 0; ring < RINGS; ring++)
    {
        //縦の角度（-90度〜+90度）
        float angleX1 = -DX_PI_F / 2.0f + DX_PI_F * ring / RINGS;
        float angleX2 = -DX_PI_F / 2.0f + DX_PI_F * (ring + 1) / RINGS;

        for (int seg = 0; seg < SEGMENTS; seg++)
        {
            //横の角度（0度〜360度）
            float angleY1 = DX_TWO_PI_F * seg / SEGMENTS;
            float angleY2 = DX_TWO_PI_F * (seg + 1) / SEGMENTS;

            VERTEX3D p1 = MakeVertex(center, angleY1, angleX1);
            VERTEX3D p2 = MakeVertex(center, angleY2, angleX1);
            VERTEX3D p3 = MakeVertex(center, angleY2, angleX2);
            VERTEX3D p4 = MakeVertex(center, angleY1, angleX2);

            //四角形を三角形2つに分けて登録する
            vertex[vertexNum++] = p1;
            vertex[vertexNum++] = p2;
            vertex[vertexNum++] = p3;

            vertex[vertexNum++] = p1;
            vertex[vertexNum++] = p3;
            vertex[vertexNum++] = p4;
        }
    }

    //球の内側を見るので、裏面も描く
    SetUseBackCulling(FALSE);

    //空は一番奥にあるものとして描き、足場に上書きさせる
    SetWriteZBuffer3D(FALSE);
    DrawPolygon3D(
        vertex,
        SEGMENTS * RINGS * 2,
        (skyGraph != -1) ? skyGraph : DX_NONE_GRAPH,
        FALSE
    );
    SetWriteZBuffer3D(TRUE);
}
