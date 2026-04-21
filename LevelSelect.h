#pragma once

struct System;
struct Object;

void LoadMap(const char* fileName, System* system, Object* player, Object** box, Object** target, Object** wall);
int GetLevelCount(const char* folderPath);
void DrawMapPreview(int offsetX, int offsetY, float scale, const char* fileName);
