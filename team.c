#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "team.h"

static void readLine(char *buffer, size_t size)
{
	if (fgets(buffer, (int)size, stdin) == NULL) {
		buffer[0] = '\0';
		return;
	}

	if (strchr(buffer, '\n') == NULL && strchr(buffer, '\r') == NULL) {
		int character;
		while ((character = getchar()) != '\n' && character != EOF) {
		}
	}
	buffer[strcspn(buffer, "\r\n")] = '\0';
}

void initPlayer(Player *player)
{
	char name[sizeof player->name];
	char surname[sizeof player->surname];
	char input[32];
	char *end;
	long years;
	long score;

	if (player == NULL) {
		return;
	}

	printf("Enter the player's name :\n");
	readLine(name, sizeof name);
	strcpy(player->name, name);

	printf("Enter the player's surname :\n");
	readLine(surname, sizeof surname);
	strcpy(player->surname, surname);

	printf("How many years old ? :\n");
	do {
		readLine(input, sizeof input);
		years = strtol(input, &end, 10);
	} while (*input == '\0' || *end != '\0' || years < 0 || years > 32767);
	player->years = (short)years;

	do {
		printf("Enter his score :\n");
		readLine(input, sizeof input);
		score = strtol(input, &end, 10);
	} while (*input == '\0' || *end != '\0' || score <= 0 || score > 100);

	player->score = (short)score;
}