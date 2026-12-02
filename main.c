#include "team.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int readLine(const char *prompt, char *buffer, size_t size)
{
    int character;
    size_t length;

    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }
    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        character = getchar();
        if (character != '\n' && character != EOF) {
            while (character != '\n' && character != EOF) {
                character = getchar();
            }
            puts("Saisie trop longue.");
            return 0;
        }
    }
    length = strcspn(buffer, "\r\n");
    buffer[length] = '\0';
    return 1;
}

static int readNumber(const char *prompt, long minimum, long maximum, long *number)
{
    char input[64];
    char *end;
    long value;

    if (!readLine(prompt, input, sizeof input)) {
        return 0;
    }
    errno = 0;
    value = strtol(input, &end, 10);
    if (input[0] == '\0' || *end != '\0' || errno == ERANGE || value < minimum || value > maximum) {
        puts("Valeur invalide.");
        return 0;
    }
    *number = value;
    return 1;
}

static int readName(const char *prompt, char *name, size_t size)
{
    if (!readLine(prompt, name, size)) {
        return 0;
    }
    if (name[0] == '\0') {
        puts("Le nom ne peut pas etre vide.");
        return 0;
    }
    return 1;
}

static int selectTeam(const TeamCollection *collection, size_t *index)
{
    long choice;
    if (collection->teamCount == 0) {
        puts("Aucune equipe a selectionner.");
        return 0;
    }
    printTeams(collection);
    if (!readNumber("Numero de l'equipe : ", 1, (long)collection->teamCount, &choice)) {
        return 0;
    }
    *index = (size_t)(choice - 1);
    return 1;
}

static int saveCurrent(const TeamCollection *collection)
{
    char error[256];
    if (!saveTeams(collection, "teams.dat", error, sizeof error)) {
        fprintf(stderr, "%s\n", error);
        return 0;
    }
    puts("Donnees sauvegardees.");
    return 1;
}

static void addTeamFromInput(TeamCollection *collection)
{
    char name[64];
    if (readName("Nom de l'equipe : ", name, sizeof name)) {
        if (addTeam(collection, name)) {
            puts("Equipe ajoutee.");
            saveCurrent(collection);
        } else {
            puts("Erreur d'allocation memoire.");
        }
    }
}

static void renameTeamFromInput(TeamCollection *collection)
{
    char name[64];
    size_t index;
    if (selectTeam(collection, &index) && readName("Nouveau nom : ", name, sizeof name)) {
        renameTeam(collection, index, name);
        puts("Equipe modifiee.");
        saveCurrent(collection);
    }
}

static void deleteTeamFromInput(TeamCollection *collection)
{
    size_t index;
    if (selectTeam(collection, &index)) {
        deleteTeam(collection, index);
        puts("Equipe supprimee.");
        saveCurrent(collection);
    }
}

static void addPlayerFromInput(TeamCollection *collection)
{
    Player player = {0};
    size_t index;
    long years;
    long score;

    if (!selectTeam(collection, &index) ||
        !readName("Prenom : ", player.name, sizeof player.name) ||
        !readName("Nom : ", player.surname, sizeof player.surname) ||
        !readNumber("Age : ", 0, 32767, &years) ||
        !readNumber("Score (1-100) : ", 1, 100, &score)) {
        return;
    }
    player.years = (short)years;
    player.score = (short)score;
    if (addPlayer(collection, index, &player)) {
        puts("Joueur ajoute.");
        saveCurrent(collection);
    } else {
        puts("Erreur d'allocation memoire.");
    }
}

static void removePlayerFromInput(TeamCollection *collection)
{
    size_t teamIndex;
    long playerIndex;
    Team *team;

    if (!selectTeam(collection, &teamIndex)) {
        return;
    }
    team = &collection->teams[teamIndex];
    if (team->playerCount == 0) {
        puts("Cette equipe ne contient aucun joueur.");
        return;
    }
    if (!readNumber("Numero du joueur : ", 1, (long)team->playerCount, &playerIndex)) {
        return;
    }
    removePlayer(collection, teamIndex, (size_t)(playerIndex - 1));
    puts("Joueur supprime.");
    saveCurrent(collection);
}

static void searchPlayersFromInput(const TeamCollection *collection)
{
    char query[64];
    long minAge;
    long maxAge;

    if (!readLine("Nom ou prenom (vide pour ignorer) : ", query, sizeof query) ||
        !readNumber("Age minimum : ", 0, 32767, &minAge) ||
        !readNumber("Age maximum : ", 0, 32767, &maxAge)) {
        return;
    }
    if (minAge > maxAge) {
        puts("L'age minimum doit etre inferieur ou egal a l'age maximum.");
        return;
    }
    searchPlayers(collection, query, (short)minAge, (short)maxAge);
}

int main(void)
{
    TeamCollection collection;
    char error[256];
    long choice;
    int running = 1;

    initTeams(&collection);
    if (!loadTeams(&collection, "teams.dat", error, sizeof error)) {
        fprintf(stderr, "%s\n", error);
        freeTeams(&collection);
        return 1;
    }
    while (running) {
        puts("\n--- Gestion des equipes ---");
        puts("1. Afficher les equipes");
        puts("2. Ajouter une equipe");
        puts("3. Renommer une equipe");
        puts("4. Supprimer une equipe");
        puts("5. Ajouter un joueur");
        puts("6. Supprimer un joueur");
        puts("7. Sauvegarder");
        puts("8. Classement des joueurs");
        puts("9. Rechercher / filtrer les joueurs");
        puts("0. Quitter");
        if (!readNumber("Choix : ", 0, 9, &choice)) {
            if (feof(stdin)) {
                break;
            }
            continue;
        }
        switch (choice) {
            case 1: printTeams(&collection); break;
            case 2: addTeamFromInput(&collection); break;
            case 3: renameTeamFromInput(&collection); break;
            case 4: deleteTeamFromInput(&collection); break;
            case 5: addPlayerFromInput(&collection); break;
            case 6: removePlayerFromInput(&collection); break;
            case 7: saveCurrent(&collection); break;
            case 8:
                if (!printLeaderboard(&collection)) {
                    puts("Memoire insuffisante pour calculer le classement.");
                }
                break;
            case 9: searchPlayersFromInput(&collection); break;
            case 0: running = 0; break;
        }
    }
    saveCurrent(&collection);
    freeTeams(&collection);
    return 0;
}
