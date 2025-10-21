#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_STATIONS 500
#define MAX_NAME_LENGTH 100

typedef struct Station {
    char name[MAX_NAME_LENGTH];
    int neighbors[MAX_STATIONS];
    int neighbor_count;
} Station;

Station stations[MAX_STATIONS];
int station_count = 0;

// Trouver l'indice d'une station par son nom
int find_station_index(const char *name) {
    for (int i = 0; i < station_count; i++) {
        if (strcmp(stations[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Ajouter une station au graphe
int add_station(const char *name) {
    int index = find_station_index(name);
    if (index == -1) {
        strcpy(stations[station_count].name, name);
        stations[station_count].neighbor_count = 0;
        return station_count++;
    }
    return index;
}

// Ajouter une connexion
void add_connection(const char *station1, const char *station2) {
    int index1 = add_station(station1);
    int index2 = add_station(station2);
    stations[index1].neighbors[stations[index1].neighbor_count++] = index2;
}

// Charger les données depuis un fichier txt
void load_data_from_txt(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Erreur lors de l'ouverture du fichier");
        exit(EXIT_FAILURE);
    }
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char *start = line;
        while (*start == ' ') start++;
        char *end = start + strlen(start) - 1;
        while (end > start && (*end == ' ' || *end == '\n')) *end-- = '\0';
        if (strlen(start) == 0) continue;
        char station1[MAX_NAME_LENGTH], station2[MAX_NAME_LENGTH];
        if (sscanf(start, "%[^-]->%s", station1, station2) == 2) {
            add_connection(station1, station2);
        }
    }
    fclose(file);
}


void dijkstra_shortest_path(const char *start, const char *end) {
    int start_index = find_station_index(start);
    int end_index = find_station_index(end);
    if (start_index == -1) {
        printf("La station de départ '%s' n'existe pas.\n", start);
        return;
    }
    if (end_index == -1) {
        printf("La station d'arrivée '%s' n'existe pas.\n", end);
        return;
    }
    int distances[MAX_STATIONS];
    int previous[MAX_STATIONS];
    int visited[MAX_STATIONS] = {0};
    for (int i = 0; i < station_count; i++) {
        distances[i] = INT_MAX;
        previous[i] = -1;
    }
    distances[start_index] = 0;
    for (int i = 0; i < station_count; i++) {
        int current = -1;
        for (int j = 0; j < station_count; j++) {
            if (!visited[j] && (current == -1 || distances[j] < distances[current])) {
                current = j;
            }
        }
        if (current == -1 || distances[current] == INT_MAX) {
            break;
        }
        visited[current] = 1;
        for (int j = 0; j < stations[current].neighbor_count; j++) {
            int neighbor = stations[current].neighbors[j];
            int alt = distances[current] + 1;
            if (alt < distances[neighbor]) {
                distances[neighbor] = alt;
                previous[neighbor] = current;
            }
        }
    }
    if (distances[end_index] == INT_MAX) {
        printf("Aucun chemin trouvé entre %s et %s.\n", start, end);
        return;
    }
    printf("Le chemin le plus court entre %s et %s est :\n", start, end);
    int path[MAX_STATIONS];
    int path_length = 0;
    for (int at = end_index; at != -1; at = previous[at]) {
        path[path_length++] = at;
    }
    for (int i = path_length - 1; i >= 0; i--) {
        printf("%s%s", stations[path[i]].name, (i > 0 ? " -> " : "\n"));
    }
}

// Menu 
int main() {
    load_data_from_txt("metroparis.txt");
    while (1) {
        printf("\nMenu :\n");
        printf("1. Trouver un chemin\n");
        printf("2. Afficher le graphe\n");
        printf("3. Quitter\n");
        printf("Entrez votre choix : ");
        int choix;
        scanf("%d", &choix);
        getchar();
        if (choix == 1) {
            char start[MAX_NAME_LENGTH], end[MAX_NAME_LENGTH];
            printf("Entrez la station de départ : ");
            fgets(start, MAX_NAME_LENGTH, stdin);
            start[strcspn(start, "\n")] = '\0';
            printf("Entrez la station d'arrivée : ");
            fgets(end, MAX_NAME_LENGTH, stdin);
            end[strcspn(end, "\n")] = '\0';
            dijkstra_shortest_path(start, end);
        } else if (choix == 2) {
            for (int i = 0; i < station_count; i++) {
                printf("%s : ", stations[i].name);
                for (int j = 0; j < stations[i].neighbor_count; j++) {
                    printf("%s%s", stations[stations[i].neighbors[j]].name,
                           j < stations[i].neighbor_count - 1 ? ", " : "");
                }
                printf("\n");
            }
        } else if (choix == 3) {
            break;
        } else {
            printf("Choix invalide. Réessayer.\n");
        }
    }
    return 0;
}