#include "DxLib.h"
#include "Struct.h"
#include "Main.h"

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
		true,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
	};

	Object* box = nullptr;
	Object* wall = nullptr;
	Object* target = nullptr;

	Object player;
	player.pos.x = 0;
	player.pos.y = 0;
	player.dest.x = player.pos.x;
	player.dest.y = player.pos.y;
	player.size.width = 50;
	player.size.height = 50;
	player.speed = 2;
	player.color = GetColor(0, 0, 255);
	player.isMoving = false;

	int images[] =
	{
		LoadGraph("Data/Images/wall.png"),
		LoadGraph("Data/Images/box.png"),
		LoadGraph("Data/Images/target.png"),
		LoadGraph("Data/Images/player.png"),
	};
	


	// ------------------------------------------------------------
	system.totalLevel = GetLevelCount("Data/Levels"); // フォルダを指定
	while (system.mainLoop)
	{
		ClearDrawScreen();
		system.timer++;

		if (CheckHitKey(KEY_INPUT_RETURN)) // スペースキーの状態。0なら押していない間、1なら押した瞬間、2ならホールド
		{
			if (system.inputConfirmbutton == 0) system.inputConfirmbutton = 1;
			else system.inputConfirmbutton = 2;
		}
		else
		{
			system.inputConfirmbutton = 0;
		}

		switch (system.scene)
		{
		case TITLE:
			Title(&system);
			break;
		case MODESELECT:
			ModeSelect(&system);
			break;
		case LEVELSELECT:
			LevelSelect(&system, &player, &box, &target, &wall);
			break;
		case GAME:
			Game(&system, &player, &box, &target, &wall, images);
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

	delete[] box;
	delete[] target;
	delete[] wall;
	InitGraph();
	InitSoundMem();
	DxLib_End();	// DXライブラリ使用の終了処理
	return 0;		// ソフト終了
}