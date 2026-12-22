
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 15000
#define NAME_LEN 256

typedef struct {
    char name[NAME_LEN];
    int score;
} Player;

int binarySearch(Player players[], int size, char target[]) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        int cmp = strcmp(players[mid].name, target);

        if (cmp == 0) {
            return mid;
        }
        if (cmp < 0) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    return -1;
}

int main() {
    int T;
    Player players[MAX];

    scanf("%d", &T);

    for (int i = 0; i < T; i++) {
        scanf("%255s %d", players[i].name, &players[i].score);
    }

    int M;
    scanf("%d", &M);

    for (int i = 0; i < M; i++) {
        char P1[NAME_LEN], P2[NAME_LEN];

        scanf("%255s %255s", P1, P2);

        if (strcmp(P1, P2) == 0) {
            printf("not valid\n");
            continue;
        }

        int index1 = binarySearch(players, T, P1);
        int index2 = binarySearch(players, T, P2);

        if (index1 == -1 || index2 == -1) {
            printf("not found\n");
            continue;
        }

        int scoreGap = abs(players[index1].score - players[index2].score);
        int boardGap = abs(index1 - index2);

        printf("%d %d\n", scoreGap, boardGap);
    }

    return 0;
}
