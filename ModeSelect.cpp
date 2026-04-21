#include "DxLib.h"
#include "Struct.h"

void ModeSelect(System* system)
{
	// static変数にすることで、関数が終わっても値を保持し、次のフレームで比較できる
	static int prevInputY = 0;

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

	// --- 決定処理 ---
	if (system->inputConfirmbutton == 1)
	{
		if (system->selectIndex == 0)
		{
			system->scene = LEVELSELECT;
		}
		else if (system->selectIndex == 1)
		{
			// 終了処理
			system->mainLoop = false;
		}
	}
	// --- 描画処理 ---
	DrawFormatString(200, 150, GetColor(255, 255, 255), "MENU");
	DrawString(200, 200, "ゲーム開始", (system->selectIndex == 0) ? GetColor(255, 0, 0) : GetColor(255, 255, 255));
	DrawString(200, 240, "終了", (system->selectIndex == 1) ? GetColor(255, 0, 0) : GetColor(255, 255, 255));
}