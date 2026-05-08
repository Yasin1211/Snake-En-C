#pragma once
#include <stdio.h>
#include "Game.h"

#define DEFAULT_APPLE_VALUE 10

typedef struct {
	Position pos;
	uint value;
}Apple;

void ChangeApplePosition(Apple* apple) {
	apple->pos.x = (rand() % (MAX_GRID_SIZE-1)) + 2;
	apple->pos.y = (rand() % (MAX_GRID_SIZE-1)) + 2;
}

Apple InitApple() {
	Apple apple;
	ChangeApplePosition(&apple);
	apple.value = DEFAULT_APPLE_VALUE;
	return apple;
}

void DrawApple(Apple* apple) {
	gotoxy(apple->pos.x, apple->pos.y);
	printf("A");
}