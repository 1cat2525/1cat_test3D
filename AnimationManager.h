#pragma once

class AnimationManager
{
public:

    void Initialize();

    void Update();

    int GetCurrentModel() const;

    void SetAnimation(int index);

private:

    int modelHandle[2];

    int currentAnimation = 0;
};