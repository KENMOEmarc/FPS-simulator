#include <stdio.h>
#include "team.h"

int main(void)
{
    Team team = {
        "Urus Noire",
        {"KENMOE", "Marc", 100, 47},
        {"", "", 0, 0}
    };

    printf("Team: %s\n\n", team.name);

    printf("Updating player 1\n");
    initPlayer(&team.player1);

    printf("\nUpdating player 2\n");
    initPlayer(&team.player2);

    printf("\nTeam summary\n");
    printf("%s\n", team.name);
    printf("1. %s %s, %d years, score: %d\n",
           team.player1.name,
           team.player1.surname,
           team.player1.years,
           team.player1.score);
    printf("2. %s %s, %d years, score: %d\n",
           team.player2.name,
           team.player2.surname,
           team.player2.years,
           team.player2.score);

    return 0;
}
