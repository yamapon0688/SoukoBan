#include "DxLib.h"
#include "Struct.h"
#include "Game.h"

void Game(System* system, Object* player, Object** box, Object** target, Object** wall, int* images)
{
    // 全オブジェクトの座標更新
    if (player->isMoving)
    {
        if (player->pos.x < player->dest.x) player->pos.x += MOVE_SPEED;
        else if (player->pos.x > player->dest.x) player->pos.x -= MOVE_SPEED;
        if (player->pos.y < player->dest.y) player->pos.y += MOVE_SPEED;
        else if (player->pos.y > player->dest.y) player->pos.y -= MOVE_SPEED;
        if (player->pos.x == player->dest.x && player->pos.y == player->dest.y) player->isMoving = false;
    }
    for (int i = 0; i < system->currentBoxCount; i++)
    {
        if ((*box)[i].isMoving)
        {
            if ((*box)[i].pos.x < (*box)[i].dest.x) (*box)[i].pos.x += MOVE_SPEED;
            else if ((*box)[i].pos.x > (*box)[i].dest.x) (*box)[i].pos.x -= MOVE_SPEED;
            if ((*box)[i].pos.y < (*box)[i].dest.y) (*box)[i].pos.y += MOVE_SPEED;
            else if ((*box)[i].pos.y > (*box)[i].dest.y) (*box)[i].pos.y -= MOVE_SPEED;
            if ((*box)[i].pos.x == (*box)[i].dest.x && (*box)[i].pos.y == (*box)[i].dest.y) (*box)[i].isMoving = false;
        }
    }

    // 入力待ち
    bool anyBoxMoving = false;
    for (int i = 0; i < system->currentBoxCount; i++)
    {
        if ((*box)[i].isMoving) anyBoxMoving = true;
    }

    if (!player->isMoving && !anyBoxMoving)
    {
        int vx = CheckHitKey(KEY_INPUT_D) - CheckHitKey(KEY_INPUT_A);
        int vy = 0;
        if (vx == 0) vy = CheckHitKey(KEY_INPUT_S) - CheckHitKey(KEY_INPUT_W);

        if (vx != 0 || vy != 0)
        {
            int targetX = player->pos.x + (vx * TILE_SIZE);
            int targetY = player->pos.y + (vy * TILE_SIZE);
            bool canMove = true; // プレイヤーが進めるかどうか

            // プレイヤーの先にボックスがあるか
            for (int i = 0; i < system->currentBoxCount; i++)
            {
                if ((*box)[i].pos.x == targetX && (*box)[i].pos.y == targetY)
                {
                    int boxNextX = (*box)[i].pos.x + (vx * TILE_SIZE);
                    int boxNextY = (*box)[i].pos.y + (vy * TILE_SIZE);

                    // 荷物の先に別の荷物がないかチェック（BOX_MAXが1より大きい場合）
                    for (int j = 0; j < system->currentBoxCount; j++)
                    {
                        if ((*box)[j].pos.x == boxNextX && (*box)[j].pos.y == boxNextY)
                        {
                            canMove = false; // 荷物が重なるので動けない
                        }
                    }

                    for (int j = 0; j < system->currentWallCount; j++)
                    {
                        if ((*wall)[j].pos.x == boxNextX && (*wall)[j].pos.y == boxNextY)
                        {
                            canMove = false;
                        }
                    }
                    // 荷物が画面外（壁）にいかないか等のチェック
                    if ((boxNextX < 0 || boxNextX >= WIDTH) || (boxNextY < 0 || boxNextY >= HEIGHT))
                    {
                        canMove = false;
                    }
                    if ((targetX < 0 || targetX >= WIDTH) || (targetY < 0 || targetY >= HEIGHT))
                    {
                        canMove = false;
                    }

                    if (canMove)
                    {
                        (*box)[i].dest.x = boxNextX;
                        (*box)[i].dest.y = boxNextY;
                        (*box)[i].isMoving = true;
                    }
                }
            }

            for (int i = 0; i < system->currentWallCount; i++)
            {
                if ((*wall)[i].pos.x == targetX && (*wall)[i].pos.y == targetY)
                {
                    canMove = false;
                }
            }


            // 全てのチェックを通った場合のみ、プレイヤーも移動開始
            if (canMove)
            {
                player->dest.x = targetX;
                player->dest.y = targetY;
                player->isMoving = true;
                system->moveCount++;
            }
        }
    }
    if (CheckHitKey(KEY_INPUT_R)) // Rキーでリセット
    {
        system->gameTime = 0;
        system->moveCount = 0;
        char fileName[32];
        sprintf_s(fileName, "Data/Levels/Level%d.csv", system->currentLevel);
        LoadMap(fileName, system, player, box, target, wall); // 仮
    }

    Check(system, *box, *target);
    Draw(system, player, *box, *target, *wall, images);
}


void Draw(System* system, Object* player, Object* box, Object* target, Object* wall, int* images)
{
	// マップを画面中央に表示するためのオフセットを計算
	int mapPixelWidth = system->mapWidth * TILE_SIZE;
	int mapPixelHeight = system->mapHeight * TILE_SIZE;
	int offsetX = (WIDTH - mapPixelWidth) / 2;
	int offsetY = (HEIGHT - mapPixelHeight) / 2;
	if (offsetX < 0) offsetX = 0;
	if (offsetY < 0) offsetY = 0;

	// マップ領域の枠を描画
	DrawBox(offsetX, offsetY, offsetX + mapPixelWidth, offsetY + mapPixelHeight, GetColor(0, 180, 255), false);

    // 壁
    if (wall != nullptr)
    {
        for (int i = 0; i < system->currentWallCount; i++)
        {
            int px = wall[i].pos.x + offsetX;
            int py = wall[i].pos.y + offsetY;
            if (images[0] != -1)
            {
                DrawExtendGraph(px - wall[i].size.width / 2, py - wall[i].size.height / 2,
                    px + wall[i].size.width / 2, py + wall[i].size.height / 2, images[0], true);
                continue;
            }
            DrawBox(px - wall[i].size.width / 2, py - wall[i].size.height / 2,
                px + wall[i].size.width / 2, py + wall[i].size.height / 2, wall[i].color, true);
        }
    }
	// 箱
	if (box != nullptr)
	{
		for (int i = 0; i < system->currentBoxCount; i++)
		{
			int px = box[i].pos.x + offsetX;
			int py = box[i].pos.y + offsetY;
            if(images[1] != -1)
            {
                DrawGraph(px - box[i].size.width / 2, py - box[i].size.height / 2, images[1], true);
                continue;
			}
			DrawBox(px - box[i].size.width / 2, py - box[i].size.height / 2,
				px + box[i].size.width / 2, py + box[i].size.height / 2, box[i].color, true);
		}
	}

	// ターゲット
	if (target != nullptr)
	{
		for (int i = 0; i < system->currentTargetCount; i++)
		{
			int px = target[i].pos.x + offsetX;
			int py = target[i].pos.y + offsetY;
            if (images[2] != -1)
            {
                DrawGraph(px - target[i].size.width / 2, py - target[i].size.height / 2, images[2], true);
                continue;
            }
			DrawBox(px - target[i].size.width / 2, py - target[i].size.height / 2,
				px + target[i].size.width / 2, py + target[i].size.height / 2, target[i].color, true);
		}
	}

    // プレイヤー
    if (player != nullptr)
    {
        int px = player->pos.x + offsetX;
        int py = player->pos.y + offsetY;
        DrawBox(px - player->size.width / 2, py - player->size.height / 2,
            px + player->size.width / 2, py + player->size.height / 2, player->color, true);
    }

    DrawFormatString(0, 0, GetColor(0, 0, 0) , "moveCount：%d", system->moveCount);
}
void Check(System* system, Object* box, Object* target)
{
    // ターゲットのフラグをすべてリセット
    for (int i = 0; i < system->currentTargetCount; i++)
    {
        target[i].flag = false;
    }

    // 2. 箱とターゲットの当たり判定
    for (int i = 0; i < system->currentBoxCount; i++)
    {
        bool onTarget = false; // この箱がターゲットに乗っているか
        for (int j = 0; j < system->currentTargetCount; j++)
        {
            int dx = abs(box[i].pos.x - target[j].pos.x);
            int dy = abs(box[i].pos.y - target[j].pos.y);

            // 当たり判定
            if (dx <= 1 && dy <= 1)
            {
                target[j].flag = true;
                onTarget = true;
            }
        }

        // 箱の色を更新
        if (onTarget) box[i].color = GetColor(255, 255, 0); // 重なっていたら黄色
        else          box[i].color = GetColor(0, 255, 0);   // 通常は緑
    }

    // Check関数内の修正
    int count = 0;
    // 存在するターゲットの数だけチェック（boxIdxなどで管理している実際の数）
    for (int i = 0; i < system->currentTargetCount; i++)
    {
        if (target[i].flag) count++;
    }

    if (count == system->currentBoxCount && count > 0) // 0個の時は除外
    {
        system->gameTime = system->timer;
        system->scene = RESULT;
        SetBackgroundColor(0, 0, 0);
    }
}