#include "team.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <stdint.h>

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

static void setError(char *error, size_t errorSize, const char *message)
{
    if (errorSize > 0) {
        snprintf(error, errorSize, "%s", message);
    }
}

static int readFileLine(FILE *file, char *line, size_t lineSize)
{
    size_t length;

    if (fgets(line, (int)lineSize, file) == NULL) {
        return 0;
    }
    length = strcspn(line, "\r\n");
    if (line[length] == '\0' && length == lineSize - 1 && !feof(file)) {
        int character;
        while ((character = fgetc(file)) != '\n' && character != EOF) {
        }
        return 0;
    }
    line[length] = '\0';
    return 1;
}

static int readCount(FILE *file, size_t *count)
{
    char line[64];
    char *end;
    unsigned long long value;

    if (!readFileLine(file, line, sizeof line) || line[0] == '-') {
        return 0;
    }
    errno = 0;
    value = strtoull(line, &end, 10);
    if (line[0] == '\0' || *end != '\0' || errno == ERANGE || value > 10000) {
        return 0;
    }
    *count = (size_t)value;
    return 1;
}

int loadTeams(TeamCollection *collection, const char *path, char *error, size_t errorSize)
{
    FILE *file = fopen(path, "r");
    TeamCollection loaded;
    char line[128];
    size_t teamCount;
    size_t i;

    if (file == NULL) {
        if (errno == ENOENT) {
            return 1;
        }
        snprintf(error, errorSize, "Impossible d'ouvrir %s : %s", path, strerror(errno));
        return 0;
    }
    initTeams(&loaded);
    if (!readFileLine(file, line, sizeof line) || strcmp(line, "TEAMDB 1") != 0 ||
        !readCount(file, &teamCount)) {
        setError(error, errorSize, "Fichier de sauvegarde invalide.");
        goto failed;
    }
    for (i = 0; i < teamCount; i++) {
        size_t playerCount;
        size_t j;

        if (!readFileLine(file, line, sizeof line) || line[0] == '\0' ||
            strlen(line) >= sizeof loaded.teams[0].name || !addTeam(&loaded, line) ||
            !readCount(file, &playerCount)) {
            setError(error, errorSize, "Donnees d'equipe invalides ou memoire insuffisante.");
            goto failed;
        }
        for (j = 0; j < playerCount; j++) {
            Player player = {0};
            char numbers[64];
            char *end;
            char *scoreStart;
            long years;
            long score;

            if (!readFileLine(file, player.name, sizeof player.name) || player.name[0] == '\0' ||
                !readFileLine(file, player.surname, sizeof player.surname) || player.surname[0] == '\0' ||
                !readFileLine(file, numbers, sizeof numbers)) {
                setError(error, errorSize, "Donnees de joueur invalides.");
                goto failed;
        }
        errno = 0;
        years = strtol(numbers, &end, 10);
        if (end == numbers || errno == ERANGE) {
                setError(error, errorSize, "Donnees de joueur invalides.");
                goto failed;
        }
        while (isspace((unsigned char)*end)) {
                end++;
        }
        scoreStart = end;
        errno = 0;
        score = strtol(scoreStart, &end, 10);
        if (scoreStart == end || errno == ERANGE) {
                setError(error, errorSize, "Donnees de joueur invalides.");
                goto failed;
        }
        while (isspace((unsigned char)*end)) {
                end++;
        }
        if (*end != '\0' ||
                years < 0 || years > 32767 || score < 1 || score > 100) {
                setError(error, errorSize, "Donnees de joueur invalides.");
                goto failed;
            }
            player.years = (short)years;
            player.score = (short)score;
            if (!addPlayer(&loaded, loaded.teamCount - 1, &player)) {
                setError(error, errorSize, "Memoire insuffisante pendant le chargement.");
                goto failed;
            }
        }
    }
    if (readFileLine(file, line, sizeof line) || ferror(file)) {
        setError(error, errorSize, "Le fichier de sauvegarde contient des donnees supplementaires.");
        goto failed;
    }
    fclose(file);
    freeTeams(collection);
    *collection = loaded;
    return 1;

failed:
    fclose(file);
    freeTeams(&loaded);
    return 0;
}

int saveTeams(const TeamCollection *collection, const char *path, char *error, size_t errorSize)
{
    char temporaryPath[256];
    FILE *file;
    size_t i;
    size_t j;
    int failed = 0;

    if (snprintf(temporaryPath, sizeof temporaryPath, "%s.tmp", path) >= (int)sizeof temporaryPath) {
        setError(error, errorSize, "Chemin de sauvegarde trop long.");
        return 0;
    }
    file = fopen(temporaryPath, "w");
    if (file == NULL) {
        snprintf(error, errorSize, "Impossible de creer %s : %s", temporaryPath, strerror(errno));
        return 0;
    }
    if (fprintf(file, "TEAMDB 1\n%zu\n", collection->teamCount) < 0) {
        failed = 1;
    }
    for (i = 0; !failed && i < collection->teamCount; i++) {
        const Team *team = &collection->teams[i];
        if (fprintf(file, "%s\n%zu\n", team->name, team->playerCount) < 0) {
            failed = 1;
            break;
        }
        for (j = 0; j < team->playerCount; j++) {
            const Player *player = &team->players[j];
            if (fprintf(file, "%s\n%s\n%d %d\n", player->name, player->surname,
                        player->years, player->score) < 0) {
                failed = 1;
                break;
            }
        }
    }
    if (fclose(file) != 0) {
        failed = 1;
    }
    if (failed || rename(temporaryPath, path) != 0) {
        int savedErrno = errno;
        remove(temporaryPath);
        snprintf(error, errorSize, "Impossible d'enregistrer %s : %s", path,
                 failed ? "erreur d'ecriture" : strerror(savedErrno));
        return 0;
    }
    return 1;
}

typedef struct {
    const Player *player;
    const char *teamName;
} PlayerReference;

static int comparePlayers(const void *left, const void *right)
{
    const PlayerReference *a = left;
    const PlayerReference *b = right;

    if (a->player->score != b->player->score) {
        return a->player->score > b->player->score ? -1 : 1;
    }
    return strcmp(a->player->surname, b->player->surname);
}

int printLeaderboard(const TeamCollection *collection)
{
    size_t playerCount = 0;
    size_t i;
    size_t next = 0;
    PlayerReference *players;

    for (i = 0; i < collection->teamCount; i++) {
        if (collection->teams[i].playerCount > SIZE_MAX - playerCount) {
            return 0;
        }
        playerCount += collection->teams[i].playerCount;
    }
    if (playerCount == 0) {
        puts("Aucun joueur a classer.");
        return 1;
    }
    if (playerCount > SIZE_MAX / sizeof *players) {
        return 0;
    }
    players = malloc(playerCount * sizeof *players);
    if (players == NULL) {
        return 0;
    }
    for (i = 0; i < collection->teamCount; i++) {
        size_t j;
        for (j = 0; j < collection->teams[i].playerCount; j++) {
            players[next].player = &collection->teams[i].players[j];
            players[next].teamName = collection->teams[i].name;
            next++;
        }
    }
    qsort(players, playerCount, sizeof *players, comparePlayers);
    puts("\n--- Classement des joueurs ---");
    for (i = 0; i < playerCount; i++) {
        printf("%zu. %s %s - %d points (%s)\n", i + 1,
               players[i].player->name, players[i].player->surname,
               players[i].player->score, players[i].teamName);
    }
    free(players);
    return 1;
}

static int containsIgnoreCase(const char *text, const char *query)
{
    size_t queryLength = strlen(query);
    const char *position;

    if (queryLength == 0) {
        return 1;
    }
    for (; *text != '\0'; text++) {
        for (position = query; *position != '\0' && text[position - query] != '\0'; position++) {
            if (tolower((unsigned char)text[position - query]) != tolower((unsigned char)*position)) {
                break;
            }
        }
        if (*position == '\0') {
            return 1;
        }
    }
    return 0;
}

void searchPlayers(const TeamCollection *collection, const char *query, short minAge, short maxAge)
{
    size_t i;
    size_t matches = 0;

    for (i = 0; i < collection->teamCount; i++) {
        const Team *team = &collection->teams[i];
        size_t j;
        for (j = 0; j < team->playerCount; j++) {
            const Player *player = &team->players[j];
            if (player->years >= minAge && player->years <= maxAge &&
                (containsIgnoreCase(player->name, query) ||
                 containsIgnoreCase(player->surname, query))) {
                printf("%s %s, %d ans, score : %d (%s)\n",
                       player->name, player->surname, player->years, player->score, team->name);
                matches++;
            }
        }
    }
    if (matches == 0) {
        puts("Aucun joueur correspondant.");
    }
}