#ifndef TEAM_H
#define TEAM_H

#include <stddef.h>

typedef struct {
    char name[64];
    char surname[64];
    short years;
    short score;
} Player;

typedef struct {
    char name[64];
    Player *players;
    size_t playerCount;
} Team;

typedef struct {
    Team *teams;
    size_t teamCount;
} TeamCollection;

void initTeams(TeamCollection *collection);
void freeTeams(TeamCollection *collection);
int addTeam(TeamCollection *collection, const char *name);
int renameTeam(TeamCollection *collection, size_t teamIndex, const char *name);
int deleteTeam(TeamCollection *collection, size_t teamIndex);
int addPlayer(TeamCollection *collection, size_t teamIndex, const Player *player);
int removePlayer(TeamCollection *collection, size_t teamIndex, size_t playerIndex);
void printTeams(const TeamCollection *collection);
int loadTeams(TeamCollection *collection, const char *path, char *error, size_t errorSize);
int saveTeams(const TeamCollection *collection, const char *path, char *error, size_t errorSize);
int printLeaderboard(const TeamCollection *collection);
void searchPlayers(const TeamCollection *collection, const char *query, short minAge, short maxAge);

#endif
