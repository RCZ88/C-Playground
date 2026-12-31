//
// Created by clementzhao on 23/12/2026.
//


/*
typedef struct {
    unsigned int contractId;
    char hunter[24];
    char creature[24];
    unsigned int difficulty; // {1:easy, 2:medium, 3:hard}
    unsigned int score;
    unsigned int cleared; //bool
}Hunt;
*/

#include <stdio.h>

void f() {
    FILE *file = fopen("testdata.in", "r");

    if (file == NULL) {
        printf("FUCK YOU!");
    }

    int T;
    fscanf(file, "%d", &T);
    for (int i = 0; i < T; i++) {
        int n, a, b;
        fscanf(file, "%d %d %d", &n, &a, &b);
        char in[10000];
        fscanf(file, "%s", in);

    }
    
}



int main(int argc, char *argv[]) {

}
