#include "DxLib.h"
#include "Struct.h"
#include "LevelSelect.h"

void LevelSelect(System* system, Object* player, Object** box, Object** target, Object** wall)
{

	static int prevInputY = 0;
	int inputY = CheckHitKey(KEY_INPUT_S) - CheckHitKey(KEY_INPUT_W);

	// ボタンの描画
	DrawBox(40, 25, 150, 150, 0x888888, true);

	// レベル番号の表示
	DrawFormatString(55, 30, 0xffffff, "Level %d", system->selectIndex + 1);
	// ここで前回提案した DrawMapPreview を呼び出す
	char fileName[32];
	sprintf_s(fileName, "Data/Levels/Level%d.csv", system->selectIndex + 1);
	DrawMapPreview(50, 50, 0.1f, fileName);
	if (inputY != 0 && prevInputY == 0) {
		system->selectIndex += inputY;
		if (system->selectIndex < 0) system->selectIndex = system->totalLevel - 1;
		if (system->selectIndex > system->totalLevel - 1) system->selectIndex = 0;
	}
	prevInputY = inputY;

	if (system->inputConfirmbutton == 1) {
		char fileName[32];
		sprintf_s(fileName, "Data/Levels/Level%d.csv", system->selectIndex + 1);

		// ステージ読み込みと変数のリセット
		LoadMap(fileName, system, player, box, target, wall);
		system->moveCount = 0;
		system->timer = 0;
		system->currentLevel = system->selectIndex + 1;
		system->scene = GAME;
		SetBackgroundColor(200, 200, 150);
	}
	DrawString(200, 150, "ステージを選んでください", GetColor(255, 255, 255));
	for (int i = 0; i < system->totalLevel; i++) {
		unsigned int color = (system->selectIndex == i) ? GetColor(255, 0, 0) : GetColor(255, 255, 255);
		DrawFormatString(200, 200 + i * 40, color, "Level %d", i + 1);
	}
	
}

void DrawMapPreview(int offsetX, int offsetY, float scale, const char* fileName)
{
	int fileHandle = FileRead_open(fileName);
	if (fileHandle == 0) return;

	// ヘッダから幅・高さを取得してヘッダ行の残りを読み飛ばす
	int mapW = 0, mapH = 0;
	if (FileRead_scanf(fileHandle, "%d , %d", &mapW, &mapH) == -1)
	{
		FileRead_close(fileHandle);
		return;
	}
	int c;
	do
	{
		c = FileRead_getc(fileHandle);
	} while (c != '\n' && c != EOF); // ヘッダ行の残りを読み飛ばす
	for (int y = 0; y < mapH; y++)
	{
		for (int x = 0; x < mapW; x++)
		{
			int val = -1;
			if (FileRead_scanf(fileHandle, "%d", &val) == -1)
			{
				x = mapW; y = mapH; break; // 読み込みエラーがあったらループを抜ける
			}
			FileRead_getc(fileHandle); // カンマ飛ばし

			// プレビュー用の座標計算（scaleを掛けて縮小）
			int px = (int)((x * TILE_SIZE + TILE_SIZE / 2) * scale);
			int py = (int)((y * TILE_SIZE + TILE_SIZE / 2) * scale);
			int size = (int)(TILE_SIZE * scale); // 縮小されたタイルサイズ

			// 種類に応じて色を変えて描画
			if (val == WALL) // 壁
			{
				DrawBox(offsetX + px - size / 2, offsetY + py - size / 2,
					offsetX + px + size / 2, offsetY + py + size / 2, GetColor(255, 0, 0), true);
			}
			else if (val == BOX) // 箱
			{
				DrawBox(offsetX + px - size / 2, offsetY + py - size / 2,
					offsetX + px + size / 2, offsetY + py + size / 2, GetColor(0, 255, 0), true);
			}
			else if (val == TARGET) // ターゲット
			{
				DrawBox(offsetX + px - size / 4, offsetY + py - size / 4,
					offsetX + px + size / 4, offsetY + py + size / 4, GetColor(255, 255, 255), true);
			}
			else if(val == PLAYER) // プレイヤー
			{
				DrawBox(offsetX + px - size / 2, offsetY + py - size / 2,
					offsetX + px + size / 2, offsetY + py + size / 2, GetColor(0, 0, 255), true);
			}
		}
	}
	FileRead_close(fileHandle);
}