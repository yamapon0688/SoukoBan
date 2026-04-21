#pragma once

struct System;
struct Object;

void Draw(System* system, Object* player, Object* box, Object* target, Object* wall, int* images);
void Check(System* system, Object* box, Object* target);
void LoadMap(const char* fileName, System* system, Object* player, Object** box, Object** target, Object** wall);