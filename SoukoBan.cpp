#include "DxLib.h"
#include "SoukoBan.h"
#include "Struct.h"


const int BOX_MAX = 2; // 仮
const int WALL_MAX = 1; // 仮
const int TILE_SIZE = 50;
const int MOVE_SPEED = 5;
void Title(System* system);
void Select(System* system, Object* player, Object* box, Object* target, Object* wall);
void Game(System* system, Object* player, Object* box, Object* target, Object* wall);
void Check(System* system, Object* box, Object* target);
void Draw(System* system, Object* player, Object* box, Object* target, Object* wall);
void Result(System* system);
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	SetWindowText("倉庫番");	// ウィンドウのタイトル
	SetGraphMode(WIDTH, HEIGHT, 32);		// ウィンドウの大きさとカラービット数の指定
	ChangeWindowMode(TRUE);					// ウィンドウモードで起動
	if (DxLib_Init() == -1) return -1;		// ライブラリ初期化　エラーが起きたら終了
	SetBackgroundColor(0, 0, 0);			// 背景色の指定
	SetDrawScreen(DX_SCREEN_BACK);			// 描画面を裏画面にする

	System system
	{
		TITLE,
		0,
		0,
		0,
		0,
	};

	// 仮-----------------------------------------
	Object box[BOX_MAX];
	for (int i = 0; i < BOX_MAX; i++)
	{
		box[i].vector.x = 700;
		box[i].vector.y = 200;
		box[i].dest.x = box[i].vector.x;
		box[i].dest.y = box[i].vector.y;
		box[i].size.width = 50;
		box[i].size.height = 50;
		box[i].color = GetColor(0, 255, 0);
		box[i].isMoving = false;
	};
	box[1].vector.x = 500;

	Object wall[WALL_MAX]; 
	for (int i = 0; i < WALL_MAX; i++)
	{
		wall[i].vector.x = 500;
		wall[i].vector.y = 400;
		wall[i].size.width = 50;
		wall[i].size.height = 50;
		box[i].color = GetColor(255, 0, 0);
	}
	Object target[BOX_MAX];
	for (int i = 0; i < BOX_MAX; i++)
	{
		target[i].vector.x = 200;
		target[i].vector.y = 500;
		target[i].size.width = 25;
		target[i].size.height = 25;
		target[i].color = GetColor(255, 255, 255);
		target[i].flag = false;
	};
	target[1].vector.x = 300;

	Object player;
	player.vector.x = TILE_SIZE * 2;
	player.vector.y = TILE_SIZE * 2;
	player.dest.x = player.vector.x;
	player.dest.y = player.vector.y;
	player.size.width = 50;
	player.size.height = 50;
	player.speed = 2;
	player.color = GetColor(0, 0, 255);
	player.isMoving = false;
	// ------------------------------------------------------------
while (true)
{
	ClearDrawScreen();
	system.timer++;
	switch (system.scene)
	{
	case TITLE:
		Title(&system);
		break;
	case SELECT:
		Select(&system, &player, box, target, wall);
		break;
	case GAME:
		Game(&system, &player, box, target, wall);
		break;
	case RESULT:
		Result(&system);
		break;
	}

	ScreenFlip();
	WaitTimer(1000 / FPS);	// 一定時間待つ
	if (ProcessMessage() == -1) break;	// Windowsから情報を受け取りエラーが起きたら終了
	if (CheckHitKey(KEY_INPUT_ESCAPE) == 1) break;	// ESCキーが押されたら終了
}
DxLib_End();	// DXライブラリ使用の終了処理
return 0;		// ソフト終了
}

void Title(System* system)
{
	DrawFormatString(0, 0, 0xffffff, "TITLE");
	if (CheckHitKey(KEY_INPUT_SPACE))
	{
		system->scene = SELECT;
	}
}

void Select(System* system, Object* player, Object* box, Object* target, Object* wall)
{
	// static変数にすることで、関数が終わっても値を保持し、次のフレームで比較できる
	static int prevInputY = 0;
	static bool canDecide = false; // シーン切り替え直後の誤爆防止用

	// 入力の取得 (Wが-1, Sが1)
	int inputY = CheckHitKey(KEY_INPUT_S) - CheckHitKey(KEY_INPUT_W);

	// --- 選択移動処理 ---
	// 「今は押されている」かつ「前回は押されていなかった」瞬間にだけ更新
	if (inputY != 0 && prevInputY == 0)
	{
		system->selectIndex += inputY;

		// 範囲ループ（0〜1の間でループさせる場合）
		if (system->selectIndex < 0) system->selectIndex = 1;
		if (system->selectIndex > 1) system->selectIndex = 0;
	}
	// 今回の入力を保存
	prevInputY = inputY;

	// --- 描画処理 ---
	DrawFormatString(200, 150, GetColor(255, 255, 255), "MENU");
	DrawString(200, 200, "ゲーム開始", (system->selectIndex == 0) ? GetColor(255, 0, 0) : GetColor(255, 255, 255));
	DrawString(200, 240, "終了", (system->selectIndex == 1) ? GetColor(255, 0, 0) : GetColor(255, 255, 255));

	// --- 決定処理 ---
	if (CheckHitKey(KEY_INPUT_RETURN))
	{
		if (system->selectIndex == 0)
		{
			system->scene = GAME;
		}
		else if (system->selectIndex == 1)
		{
			// 終了処理（DxLib_Endを呼ぶか、ループを抜けるフラグを立てる）
		}
	}
}
void Game(System* system, Object* player, Object* box, Object* target, Object* wall)
{
	// 全オブジェクトの座標更新
	if (player->isMoving)
	{
		if (player->vector.x < player->dest.x) player->vector.x += MOVE_SPEED;
		else if (player->vector.x > player->dest.x) player->vector.x -= MOVE_SPEED;
		if (player->vector.y < player->dest.y) player->vector.y += MOVE_SPEED;
		else if (player->vector.y > player->dest.y) player->vector.y -= MOVE_SPEED;
		if (player->vector.x == player->dest.x && player->vector.y == player->dest.y) player->isMoving = false;
	}

	for (int i = 0; i < BOX_MAX; i++)
	{
		if (box[i].isMoving)
		{
			if (box[i].vector.x < box[i].dest.x) box[i].vector.x += MOVE_SPEED;
			else if (box[i].vector.x > box[i].dest.x) box[i].vector.x -= MOVE_SPEED;
			if (box[i].vector.y < box[i].dest.y) box[i].vector.y += MOVE_SPEED;
			else if (box[i].vector.y > box[i].dest.y) box[i].vector.y -= MOVE_SPEED;
			if (box[i].vector.x == box[i].dest.x && box[i].vector.y == box[i].dest.y) box[i].isMoving = false;
		}
	}

	// 入力待ち
	bool anyBoxMoving = false;
	for (int i = 0; i < BOX_MAX; i++)
	{
		if (box[i].isMoving) anyBoxMoving = true;
	}

	if (!player->isMoving && !anyBoxMoving)
	{
		int vx = CheckHitKey(KEY_INPUT_D) - CheckHitKey(KEY_INPUT_A);
		int vy = 0;
		if (vx == 0) vy = CheckHitKey(KEY_INPUT_S) - CheckHitKey(KEY_INPUT_W);

		if (vx != 0 || vy != 0)
		{
			int targetX = player->vector.x + (vx * TILE_SIZE);
			int targetY = player->vector.y + (vy * TILE_SIZE);
			bool canMove = true; // プレイヤーが進めるかどうか

			// プレイヤーの先にボックスがあるか
			for (int i = 0; i < BOX_MAX; i++)
			{
				if (box[i].vector.x == targetX && box[i].vector.y == targetY)
				{
					int boxNextX = box[i].vector.x + (vx * TILE_SIZE);
					int boxNextY = box[i].vector.y + (vy * TILE_SIZE);

					// 荷物の先に別の荷物がないかチェック（BOX_MAXが1より大きい場合）
					for (int j = 0; j < BOX_MAX; j++)
					{
						if (box[j].vector.x == boxNextX && box[j].vector.y == boxNextY)
						{
							canMove = false; // 荷物が重なるので動けない
						}
					}
					
					for (int j = 0; j < WALL_MAX; j++)
					{
						if (wall[j].vector.x == boxNextX && wall[j].vector.y == boxNextY)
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
						box[i].dest.x = boxNextX;
						box[i].dest.y = boxNextY;
						box[i].isMoving = true;
					}
				}
			}

			for (int i = 0; i < WALL_MAX; i++)
			{
				if (wall[i].vector.x == targetX && wall[i].vector.y == targetY)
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


	Check(system, box, target);
	Draw(system, player, box, target, wall);
}

void Draw(System* system, Object* player, Object* box, Object* target, Object* wall)
{
	DrawBox(player->vector.x - player->size.width / 2, player->vector.y - player->size.height / 2,
		player->vector.x + player->size.width / 2, player->vector.y + player->size.height / 2, player->color, true);
	for (int i = 0; i < BOX_MAX; i++)
	{
		DrawBox(box[i].vector.x - box[i].size.width / 2, box[i].vector.y - box[i].size.height / 2,
			box[i].vector.x + box[i].size.width / 2, box[i].vector.y + box[i].size.height / 2, box[i].color, true);

		DrawBox(target[i].vector.x - target[i].size.width / 2, target[i].vector.y - target[i].size.height / 2,
			target[i].vector.x + target[i].size.width / 2, target[i].vector.y + target[i].size.height / 2, target[i].color, true);
	}
	for (int i = 0; i < WALL_MAX; i++)
	{
		DrawBox(wall[i].vector.x - wall[i].size.width / 2, wall[i].vector.y - wall[i].size.height / 2,
			wall[i].vector.x + wall[i].size.width / 2, wall[i].vector.y + wall[i].size.height / 2, wall[i].color, true);

	}
	DrawFormatString(0, 0, 0xffffff, "moveCount：%d", system->moveCount);
}

void Check(System* system, Object* box, Object* target)
{
	// ターゲットのフラグをすべてリセット
	for (int i = 0; i < BOX_MAX; i++)
	{
		target[i].flag = false;
	}

	// 2. 箱とターゲットの当たり判定
	for (int i = 0; i < BOX_MAX; i++)
	{
		bool onTarget = false; // この箱がターゲットに乗っているか

		for (int j = 0; j < BOX_MAX; j++)
		{
			int dx = abs(box[i].vector.x - target[j].vector.x);
			int dy = abs(box[i].vector.y - target[j].vector.y);

			// 当たり判定 (TILE_SIZEの半分より近い場合)
			if (dx < TILE_SIZE / 2 && dy < TILE_SIZE / 2)
			{
				target[j].flag = true;
				onTarget = true;
			}
		}

		// 箱の色を更新
		if (onTarget) box[i].color = GetColor(255, 255, 0); // 重なっていたら黄色
		else          box[i].color = GetColor(0, 255, 0);   // 通常は緑
	}

	int count = 0;
	for (int i = 0; i < BOX_MAX; i++)
	{
		if (target[i].flag) count++;
		if (count == BOX_MAX)
		{
			system->gameTime = system->timer;
			system->scene = RESULT;
		}
	}
}

void Result(System* system)
{
	DrawFormatString(0, 0, 0xffffff, "TIME : %d", system->gameTime);
	DrawFormatString(0, 50, 0xffffff, "moveCount:%d", system->moveCount);
	if (CheckHitKey(KEY_INPUT_SPACE))
	{
		system->scene = TITLE;
	}
}