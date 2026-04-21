#include "DxLib.h"

int GetLevelCount(const char* folderPath)
{
    int count = 0; // ƒŒƒxƒ‹‚Ì”
    char path[256];
    while (true)
    {
        sprintf_s(path, "%s/Level%d.csv", folderPath, count + 1);

        int handle = FileRead_open(path);
        if (handle == 0)
        {
            break;
        }
        FileRead_close(handle);
        count++;
    }
    return count;
}
