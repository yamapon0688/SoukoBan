#include "DxLib.h"
#include "Struct.h"

void LoadMap(const char* fileName, System* system, Object* player, Object** box, Object** target, Object** wall)
{
    system->boxCount = 0;
    system->targetCount = 0;
    system->wallCount = 0;

    // 古いメモリがあれば解放
    if (*box != nullptr) delete[] * box;
    if (*target != nullptr) delete[] * target;
    if (*wall != nullptr) delete[] * wall;


    // CSV読み込み
    int fileHandle = FileRead_open(fileName);
    if (fileHandle == 0) return;
    // ヘッダ読み取り（幅・高さ）
    if (FileRead_scanf(fileHandle, "%d , %d", &system->mapWidth, &system->mapHeight) == -1)
    {
        FileRead_close(fileHandle);
        return;
    }
    // ヘッダ行の残り（末尾カンマや空白、改行）を確実に読み飛ばす
    {
        int c;
        do { c = FileRead_getc(fileHandle); } while (c != '\n' && c != -1);
    }

    int totalCells = system->mapWidth * system->mapHeight;
    for (int i = 0; i < totalCells; i++)
    {
        int val;

        // %d は「空白・改行・タブ」を自動で飛ばして数字を探す
        if (FileRead_scanf(fileHandle, "%d", &val) != -1)
        {
            // 数字を読んだ直後の1文字（カンマ）を読み飛ばす（行末でも -1 を返す）
            FileRead_getc(fileHandle);
            if (val == WALL)
            {
                system->wallCount++;
            }
            else if (val == BOX)
            {
                system->boxCount++;
            }
            else if (val == TARGET)
            {
                system->targetCount++;
            }
        }
    }

    // ファイル先頭に戻す
    FileRead_seek(fileHandle, 0, SEEK_SET);

    // ヘッダを再度読み捨て（同様に）
    {
        int tmpW = 0, tmpH = 0;
        if (FileRead_scanf(fileHandle, "%d , %d", &tmpW, &tmpH) == -1)
        {
            FileRead_close(fileHandle);
            return;
        }
        int c;
        do 
        { 
            c = FileRead_getc(fileHandle);
        } while (c != '\n' && c != -1);
    }

    // 必要な配列を確保
    *box = new Object[system->boxCount];
    *target = new Object[system->targetCount];
    *wall = new Object[system->wallCount];

    // データの初期化（一旦画面外へ）
    for (int i = 0; i < system->boxCount; i++)
    {
        (*box)[i].pos.x = -100; (*box)[i].pos.y = -100;
    }
    for (int i = 0; i < system->targetCount; i++)
    {
        (*target)[i].pos.x = -100; (*target)[i].pos.y = -100;
    }
    for (int i = 0; i < system->wallCount; i++)
    {
        (*wall)[i].pos.x = -100; (*wall)[i].pos.y = -100;
    }

    int wallIdx = 0, boxIdx = 0, targetIdx = 0;

    // レベルごとの大きさに合わせてループ
    for (int y = 0; y < system->mapHeight; y++)
    {
        for (int x = 0; x < system->mapWidth; x++)
        {
            int val = -1;

            if (FileRead_scanf(fileHandle, "%d", &val) != -1)
            {
                FileRead_getc(fileHandle);

                int px = x * TILE_SIZE + TILE_SIZE / 2;
                int py = y * TILE_SIZE + TILE_SIZE / 2;

                if (val == WALL)
                {
                    if (wallIdx < system->wallCount)
                    {
                        (*wall)[wallIdx].pos.x = px;
                        (*wall)[wallIdx].pos.y = py;
                        (*wall)[wallIdx].size.width = 50;
                        (*wall)[wallIdx].size.height = 50;
                        (*wall)[wallIdx].color = GetColor(255, 0, 0);
                        wallIdx++;
                    }
                }
                else if (val == BOX)
                {
                    if (boxIdx < system->boxCount)
                    {
                        (*box)[boxIdx].pos.x = px;
                        (*box)[boxIdx].pos.y = py;
                        (*box)[boxIdx].dest = (*box)[boxIdx].pos;
                        (*box)[boxIdx].size.width = 50;
                        (*box)[boxIdx].size.height = 50;
                        (*box)[boxIdx].color = GetColor(0, 255, 0);
                        boxIdx++;
                    }
                }
                else if (val == TARGET)
                {
                    if (targetIdx < system->targetCount)
                    {
                        (*target)[targetIdx].pos.x = px;
                        (*target)[targetIdx].pos.y = py;
                        (*target)[targetIdx].size.width = 25;
                        (*target)[targetIdx].size.height = 25;
                        (*target)[targetIdx].color = GetColor(255, 255, 255);
                        targetIdx++;
                    }
                }
                else if (val == PLAYER)
                {
                    player->pos.x = px;
                    player->pos.y = py;
                    player->dest = player->pos;
                    player->isMoving = false;
                }
            }
        }
    }

    system->currentBoxCount = boxIdx;
    system->currentWallCount = wallIdx;
    system->currentTargetCount = targetIdx;
    FileRead_close(fileHandle);
}