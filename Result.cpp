#include "DxLib.h"
#include "Struct.h"

void Result(System* system)
{
	DrawFormatString(0, 0, 0xffffff, "TIME : %d", system->gameTime);
	DrawFormatString(0, 50, 0xffffff, "moveCount:%d", system->moveCount);
	if(system->inputConfirmbutton == 1)
	{
		system->scene = TITLE;
	}
}