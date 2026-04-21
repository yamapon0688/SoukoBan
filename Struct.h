#pragma once
enum Scene
{
	TITLE,
	MODESELECT,
	LEVELSELECT,
	GAME,	
	RESULT,

};

enum ObjectType
{
	WALL = 1,
	BOX = 2,
	TARGET = 3,
	PLAYER = 4,
};

struct Pos
{
	int x;
	int y;
};

struct Size
{
	int width;
	int height;
};

struct System
{
	Scene scene;
	bool mainLoop; // ÉÅÉCÉìÉãÅ[Év
	int gameTime; // 
	int timer;
	int totalLevel;
	int currentLevel;
	int moveCount;
	int selectIndex;
	int inputConfirmbutton;
	int mapWidth;
	int mapHeight;
	int boxCount;
	int currentBoxCount;
	int targetCount;
	int currentTargetCount;
	int wallCount;
	int currentWallCount;
	
};

struct Object
{
	Pos pos;
	Pos dest;
	Size size;
	int speed;
	int color;
	bool isMoving;
	bool flag;
};

const int WIDTH = 1020, HEIGHT = 720;
const int FPS = 60;
const int TILE_SIZE = 50;
const int MOVE_SPEED = 5;