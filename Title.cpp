#include "DxLib.h"
#include "Struct.h"
void Title(System* system)
{
	if (system->timer % 30 <= 20)
	{
		DrawFormatString(50, 50, 0xffffff, "Press Enter Key");
	}
	DrawFormatString(0, 0, 0xffffff, "‘qŒÉ”Ô");
	if (system->inputConfirmbutton == 1)
	{
		system->scene = MODESELECT;
	}
}