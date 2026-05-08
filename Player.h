#pragma once
#include <stdbool.h>
#include "Game.h"
#include "Apple.h"
#define START_POS_X 1
#define START_POS_Y 1

/*
Define player things (snake)
score, snake position, snake length
*/

typedef enum {
	UP,
	DOWN,
	RIGHT,
	LEFT
}Direction;

typedef struct {
	Position body[MAX_GRID_SIZE*MAX_GRID_SIZE];
	Direction direction;
	uint length; 
	uint score;
	bool isDead;
}Player;

Player InitPlayer() {
	Player p;

	p.direction = DOWN;
	p.isDead = false;
	p.length = 1;
	p.score = 0;

	p.body[0] = (Position) { START_POS_X, START_POS_Y };

	for (ushort i = 1; i < (MAX_GRID_SIZE * MAX_GRID_SIZE);i++)
		p.body[i] = (Position){ 0, 0 };

	return p;
}

void DrawPlayer(Player* player) {
	for (ushort i = 0; i < player->length; i++) {
		gotoxy(player->body[i].x, player->body[i].y);
		puts("S");
	}
}

void MovePlayer(Player* player) {
	Position temp;

	//recorrer cada posicion del cuerpo
	for (ushort i = player->length-1; i > 0; i--) {
		player->body[i] = player->body[i - 1];
	}


	switch (player->direction) {
		case UP:
			player->body[0].y--;
			return;
		case DOWN:
			player->body[0].y++;
			return;
		case RIGHT:
			player->body[0].x++;
			return;
		case LEFT:
			player->body[0].x--;
			return;
	}
}

void CheckPlayerCollision(Player* player) {
	if (player->body[0].x < 1 ||
		player->body[0].x > MAX_GRID_SIZE) {
		player->isDead = true;
		return;
	}
		

	if (player->body[0].y < 1 ||
		player->body[0].y > MAX_GRID_SIZE) {
		player->isDead = true;
		return;
	}

	for (ushort i = 1; i < player->length; i++) {
		if (player->body[0].x == player->body[i].x &&
			player->body[0].y == player->body[i].y) {
			player->isDead = true;
			return;
		}
	}
		
}


void CheckAppleCollision(Player* player, Apple* apple) {
	if (player->body[0].x == apple->pos.x && 
		player->body[0].y == apple->pos.y) {
		ChangeApplePosition(apple);
		player->length++;
		player->score += apple->value;
		return;
	}
		
}

void ControlPlayer(Player* player) {

	if ((GetAsyncKeyState(VK_LEFT) & 0x8000) &&
		(player->direction != RIGHT || player->length == 1))
		player->direction = LEFT;

	if ((GetAsyncKeyState(VK_RIGHT) & 0x8000) &&
		(player->direction != LEFT || player->length == 1))
		player->direction = RIGHT;

	if ((GetAsyncKeyState(VK_UP) & 0x8000) &&
		(player->direction != DOWN || player->length == 1))
		player->direction = UP;

	if ((GetAsyncKeyState(VK_DOWN) & 0x8000) &&
		(player->direction != UP || player->length == 1))
		player->direction = DOWN;

	if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
		player->isDead = true;
}

