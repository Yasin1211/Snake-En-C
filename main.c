#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>
#include "Game.h"
#include "Player.h"
#include "Apple.h"

int main() {

	uint score;
	srand(time(NULL));

	score = GameMatch();
	system("cls");
	printf("Puntuacion: %u", score);

	return score;
}


uint GameMatch() {

	Player player = InitPlayer();
	Apple apple = InitApple();

	//Delta time (Comparar un tiempo, con el actual)
	ULONGLONG lastTick = GetTickCount64(); //Obtener ticks antes de empezar el juego, para tener algo con que comparar

	ULONGLONG currentTick = 0;

	while (!player.isDead)
	{
		currentTick = GetTickCount64();

		ControlPlayer(&player);

		if (currentTick - lastTick >= 150)
		{
			lastTick = currentTick;
			DrawGrid();
			DrawScore(player.score);
			DrawPlayer(&player);
			DrawApple(&apple);
			MovePlayer(&player);
			CheckAppleCollision(&player, &apple);
			CheckPlayerCollision(&player);
		}
	}

	return player.score;
}
