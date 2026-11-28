#pragma once

#include "Enemy.h"
#include <vector>

struct StageSettings
{
    float enemySpeed = 1.0f;
    float bulletSpeed = 590.0f;
    float fireInterval = 1.0f;
};

class Stage
{
public:
    static StageSettings GetSettings(int stage);
    static void CreateEnemies(int stage, std::vector<Enemy>& enemies,
        int basicTexture, int shooterTexture, int diverTexture);
};
