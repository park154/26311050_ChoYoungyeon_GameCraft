#include "Stage.h"
#include <algorithm>

StageSettings Stage::GetSettings(int stage)
{
    switch (stage)
    {
    case 1: return { 1.00f, 520.0f, 1.00f };
    case 2: return { 1.10f, 550.0f, 1.00f };
    case 3: return { 1.18f, 560.0f, 1.00f };
    case 4: return { 1.25f, 620.0f, 0.85f };
    case 5: return { 1.40f, 690.0f, 0.68f };
    default: return { 1.00f, 590.0f, 1.00f };
    }
}

void Stage::CreateEnemies(int stage, std::vector<Enemy>& enemies,
    int basicTexture, int shooterTexture, int diverTexture)
{
    enemies.clear();

    const int columns = stage == 5 ? 5 : 4;
    const float spacing = stage == 5 ? 168.0f : 197.0f;
    const float firstX = stage == 5 ? 65.0f : 95.0f;

    auto addRow = [&](EnemyKind kind, int row, int texture)
    {
        for (int col = 0; col < columns; ++col)
        {
            const float x = firstX + spacing * col;
            const float y = 205.0f + row * 155.0f;
            const float phase = 0.27f * col + 0.19f * row;
            enemies.emplace_back(kind, x, y, phase, texture);
        }
    };

    addRow(EnemyKind::Basic, 0, basicTexture);

    if (stage == 1)
    {
        addRow(EnemyKind::Basic, 1, basicTexture);
    }
    else if (stage == 2)
    {
        addRow(EnemyKind::Shooter, 1, shooterTexture);
    }
    else if (stage == 3)
    {
        addRow(EnemyKind::Diver, 1, diverTexture);
        addRow(EnemyKind::Basic, 2, basicTexture);
    }
    else
    {
        addRow(EnemyKind::Shooter, 1, shooterTexture);
        addRow(EnemyKind::Diver, 2, diverTexture);
    }
}
