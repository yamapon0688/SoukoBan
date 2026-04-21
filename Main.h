#pragma once

struct System;
struct Object;

int GetLevelCount(const char* folderPath);
void Title(System* system);
void ModeSelect(System* system);
void LevelSelect(System* system, Object* player, Object** box, Object** target, Object** wall);
void Game(System* system, Object* player, Object** box, Object** target, Object** wall, int* images);
void Result(System* system);

