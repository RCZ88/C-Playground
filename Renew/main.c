//
// Created by clementzhao on 23/12/2026.
//

typedef struct {
    unsigned int contractId;
    char hunter[24];
    char creature[24];
    unsigned int difficulty; // {1:easy, 2:medium, 3:hard}
    unsigned int score;
    unsigned int cleared; //bool
}Hunt;
