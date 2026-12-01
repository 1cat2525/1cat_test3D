#include "AnimationManager.h"
#include "DxLib.h"

void AnimationManager::Initialize()
{
    modelHandle[0] =
        MV1LoadModel(
            "Assets/Player/idle.mv1"
        );

    modelHandle[1] =
        MV1LoadModel(
            "Assets/Player/running.mv1"
        );

    printfDx(
        "idle=%d run=%d\n",
        modelHandle[0],
        modelHandle[1]
    );
};



void AnimationManager::Update()
{
}

int AnimationManager::GetCurrentModel() const
{
    return modelHandle[currentAnimation];
}

void AnimationManager::SetAnimation(
    int index
)
{
    currentAnimation = index;
}