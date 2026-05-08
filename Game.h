#pragma once
#define MAX_GRID_SIZE 16
#include <windows.h>  

typedef unsigned int uint;
typedef unsigned short ushort;

void gotoxy(ushort x, ushort y) {
	COORD dwPos;
	dwPos.X = x;
	dwPos.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), dwPos);
}

void DrawGrid() {
	for (ushort x = 1; x <= MAX_GRID_SIZE; x++) {
		for (ushort y = 1; y <= MAX_GRID_SIZE; y++) {
			gotoxy(x, y);
			puts(".");
		}
	}
}

void DrawScore(uint score) {
	gotoxy(MAX_GRID_SIZE+2, 1);
	printf("Puntuacion: %u", score);
}

typedef struct {
	ushort x;
	ushort y;
}Position;


uint GameMatch();