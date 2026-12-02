#include "team.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void initTeams(TeamCollection *collection)
{
    collection->teams = NULL;
    collection->teamCount = 0;
}

void freeTeams(TeamCollection *collection)
{
    size_t i;

    for (i = 0; i < collection->teamCount; i++) {
        free(collection->teams[i].players);
    }
    free(collection->teams);
    initTeams(collection);
}

int addTeam(TeamCollection *collection, const char *name)
{
    Team *teams = realloc(collection->teams, (collection->teamCount + 1) * sizeof *teams);

    if (teams == NULL) {
        return 0;
    }
    collection->teams = teams;
    snprintf(teams[collection->teamCount].name, sizeof teams[collection->teamCount].name, "%s", name);
    teams[collection->teamCount].players = NULL;
    teams[collection->teamCount].playerCount = 0;
    collection->teamCount++;
    return 1;
}

int renameTeam(TeamCollection *collection, size_t teamIndex, const char *name)
{
    if (teamIndex >= collection->teamCount) {
        return 0;
    }
    snprintf(collection->teams[teamIndex].name, sizeof collection->teams[teamIndex].name, "%s", name);
    return 1;
}

int deleteTeam(TeamCollection *collection, size_t teamIndex)
{
    if (teamIndex >= collection->teamCount) {
        return 0;
    }
    free(collection->teams[teamIndex].players);
    memmove(&collection->teams[teamIndex], &collection->teams[teamIndex + 1],
            (collection->teamCount - teamIndex - 1) * sizeof *collection->teams);
    collection->teamCount--;
    return 1;
}

int addPlayer(TeamCollection *collection, size_t teamIndex, const Player *player)
{
    Team *team;
    Player *players;

    if (teamIndex >= collection->teamCount) {
        return 0;
    }
    team = &collection->teams[teamIndex];
    players = realloc(team->players, (team->playerCount + 1) * sizeof *players);
    if (players == NULL) {
        return 0;
    }
    team->players = players;
    team->players[team->playerCount++] = *player;
    return 1;
}

int removePlayer(TeamCollection *collection, size_t teamIndex, size_t playerIndex)
{
    Team *team;

    if (teamIndex >= collection->teamCount) {
        return 0;
    }
    team = &collection->teams[teamIndex];
    if (playerIndex >= team->playerCount) {
        return 0;
    }
    memmove(&team->players[playerIndex], &team->players[playerIndex + 1],
            (team->playerCount - playerIndex - 1) * sizeof *team->players);
    team->playerCount--;
    return 1;
}

void printTeams(const TeamCollection *collection)
{
    size_t i;
    size_t j;

    if (collection->teamCount == 0) {
        puts("Aucune equipe.");
        return;
    }
    for (i = 0; i < collection->teamCount; i++) {
        const Team *team = &collection->teams[i];
        printf("%zu. %s\n", i + 1, team->name);
        for (j = 0; j < team->playerCount; j++) {
            const Player *player = &team->players[j];
            printf("   %zu. %s %s, %d ans, score : %d\n",
                   j + 1, player->name, player->surname, player->years, player->score);
        }
    }
}