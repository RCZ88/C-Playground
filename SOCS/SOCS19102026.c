//
// Created by clementzhao on 19/10/2026.
//

#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <tgmath.h>

int threeCount = 0;

int func_recursion(int n,  int caseN) {
    if (n == 0 || n == 1) {
        // printf("Case #%d: %d %d\n", caseN, n, count);
        return n+1;
    }
    if (n % 3 == 0) {
        threeCount++;
    }
    if (n % 5 == 0) {
        // printf("Case #%d: %d %d\n", caseN, n*2, count);
        return n * 2;
    }
    int num = func_recursion(n-1,  caseN) + n + func_recursion(n-2, caseN) + n -2;

    return num;
}

static void recursion() {
    int input;
    scanf("%d",&input);
    for (int i = 0; i<input; i++) {
        int n = 0;
        scanf("%d", &n);
        threeCount = 0;
        int result = func_recursion(n,  i);
        printf("Case #%d: %d %d\n", i+1, result, threeCount);
    }
}

int func_tillOne(int n) {
    if (n == 1) {
        return 1;
    }
    if (n % 2 != 0) {
        return func_tillOne(n-1) + func_tillOne(n+1);
    }
    return func_tillOne(n/2);
}

static void tillOne() {
    int input;
    scanf("%d", &input);
    for (int i = 0; i<input; i++) {
        int n = 0;
        scanf("%d", &n);
        int out = func_tillOne(n);
        printf("Case #%d: %d\n", i+1, out);
    }
}



static void teamTrees() {
    int input;
    scanf("%d", &input);
    for (int i = 0; i<input; i++) {
        int n = 0;
        scanf("%d", &n);
        int sum = 0;
        for (int j = 0; j<n; j++) {
            int an;
            scanf("%d", &an);
            sum+=an;
        }
        printf("Case #%d: %d\n", i+1, sum);
    }
}

char *palindrome(char *str) {
    int len = strlen(str);
    char *rev = calloc(len+1, sizeof(char));
    for (int i = len-1; i >=0; i--) {
        rev[len-1-i] = str[i];
    }
    rev[len] = '\0';
    return rev;
}

static void probB() {
    int n;
    scanf("%d", &n);
    getchar();
    char str [n][1005];
    for (int i = 0; i<n; i++) {
        fgets(str[i], sizeof(str[i]), stdin);
        char palindromed[1005];
        char tempStorage[1000];
        int len = 0;
        int index = 0;
        int palinLength = 0;
        while (str[i][index] != '\0') {
            if (str[i][index] == ' ' || str[i][index+1] == '\0') {
                tempStorage[len] = '\0';
                char *pal =palindrome(tempStorage);
                memcpy(&palindromed[palinLength], pal, strlen(pal));
                palinLength += strlen(pal);
                palindromed[palinLength++] = ' ';

                len = 0;
                // continue;
            }

            tempStorage[len++] = str[i][index++];
        }
        palindromed[strlen(str[i])] = '\0';
        printf("Case #%d: %s\n", i+1, palindromed);
    }
}



static void pb() {
    int n;
    scanf("%d", &n);
    getchar();
    for (int i = 0; i<n; i++) {
        char input [1005];

        scanf("%1001[^\n]", input);
        getchar();

        char reversed[1000][1000];
        char temp[1001];
        int j = 0;
        int k = 0;
        int tempLen = 0;
        // bool exportedChunk = false;
        while (true) {
            if (input[j] == ' ' || input[j] == '\0') {
                temp[tempLen] = '\0';
                // if (!exportedChunk) {
                char *p = palindrome(temp);
                strcpy(reversed[k++], p);
                free(p);
                // exportedChunk = true;
                tempLen = 0;
                // }
                if (input[j] == '\0') {
                    break;
                }
            }else {
                // exportedChunk = false;
                temp[tempLen++] = input[j];
            }
            j++;
        }
        printf("Case #%d: ", i+1);
        for (int j = k; j>=0; j--) {
            printf("%s", reversed[j]);
            if (j != 0) {
                printf(" ");
            }
        }
        printf("\n");

    }
}

static void problemB() {
    int n;
    scanf("%d", &n);
    getchar();
    for (int i = 0; i<n; i++) {
        char input [1005];

        scanf("%1001[^\n]", input);
        getchar();

        char *p =palindrome(input);

        printf("Case #%d: %s\n", i+1, p);
        free(p);
    }
}


int gParent(int number){
    return floor((number - 1) / 2);
}
int gLeft(int number){
    return 2 * number + 1;
}
int gRight(int number){
    return 2 * number + 2;
}

int *getSums(int tree[], int sums[], int curIndex, int treeSize, int *sumIndex, int currentSum) {
    currentSum += tree[curIndex];

    int l = gLeft(curIndex);
    int r = gRight(curIndex);


    bool hasLChild = l >= 0 && l < treeSize;
    bool hasRChild = r >= 0 && r < treeSize;

    if (!hasLChild && !hasRChild) {
        sums[*sumIndex] += currentSum;
        (*sumIndex)++;
        return sums;
    }

    if (hasLChild) {
        getSums(tree, sums, l, treeSize, sumIndex, currentSum);
    }

    if (hasRChild) {
        getSums(tree, sums, r, treeSize, sumIndex, currentSum);
    }

}


static void sumOfLeaves() {
    int t;
    scanf("%d", &t);
    for (int i = 0; i<t; i++) {
        int n;
        scanf("%d", &n);
        int tree[n];
        int sums[n];
        for (int j = 0; j<n; j++) {
            scanf("%d", &tree[j]);
            sums[j] = 0;
        }

        int sIndex = 0;

        int *s = getSums(tree, sums, 0, n, &sIndex, 0);

        printf("Case #%d:\n", i+1);
        for (int j = 0; j<n; j++) {
            if (s[j] == 0) {
                break;
            }
            printf("%d\n", s[j]);
        }
    }
    
}

static char *deepCpyStr(const char *s) {
    char *copy = malloc(strlen(s) + 1);
    if (copy != NULL) {
        strcpy(copy, s);
    }
    return copy;
}

static char *fs(const char *a, const char *b, int amt) {
    char *aCpy = deepCpyStr(a);
    char *bCpy = deepCpyStr(b);

    for (int i = 2; i <= amt; i++) {
        size_t lenA = strlen(aCpy);
        size_t lenB = strlen(bCpy);

        char *cat = malloc(lenA + lenB + 1);
        if (cat == NULL) {
            free(aCpy);
            free(bCpy);
            return NULL;
        }

        strcpy(cat, bCpy);
        strcat(cat, aCpy);

        free(aCpy);
        aCpy = bCpy;
        bCpy = cat;
    }

    free(aCpy);
    return bCpy;
}

static void fiboString() {
    // printf("ENTERED fiboString\n");

    int n;
    scanf("%d", &n);

    // printf("READ n = %d\n", n);

    for (int i = 0; i < n; i++) {
        int t;
        char a[100];
        char b[100];

        scanf("%d %c %c", &t, &a[0], &b[0]);
        a[1] = '\0';
        b[1] = '\0';

        char *out = fs(a, b, t);
        if (out == NULL) return;
        printf("Case #%d: %s\n", i + 1, out);
        free(out);
    }
}

static bool isValidMove(int x, int y) {
    return x >= 0 && x < 8 && y >= 0 && y < 8;
}


static const int CORD_X = 0;
static const int CORD_Y = 1;
static const int hMoves[8][2] = {{1,2}, {-1,-2}, {1,-2}, {-1, 2}, {2, 1}, {-2,-1}, {2,-1}, {-2,1}};
int foundAmt[100];
int findAmtI;
static void moveHorse(int x, int y, int tarX, int tarY, int nMoves ) {
    if (nMoves > 6) {
        return;
    }
    for (int i =0; i<8; i++) {
        int ty = y + hMoves[i][CORD_Y];
        int tx = x + hMoves[i][CORD_X];


        if (isValidMove(tx, ty)) {
            if (tx == tarX && ty == tarY) {
                foundAmt[findAmtI++] = nMoves +1;
                printf("FOUND!");
                continue;
            }
            moveHorse(tx, ty, tarX, tarY, nMoves+1);

        }
    }
}

static void desperateHorse() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i<n; i++) {
        findAmtI = 0;
        char k[5];
        char t[5];
        scanf(" %4s %4s", k, t);
        printf("INPUTTED SUCCESSFULLY!");
        fflush(stdout);
        int k_X = k[0] - 'A';
        int k_Y = k[1] - '0';
        int t_X = t[0] - 'A';
        int t_Y = t[1] - '0';

        int m = 0;
        // int *mAddress = &m;
        moveHorse(k_X, k_Y, t_X, t_Y, m);
        int *moves = foundAmt;
        int min = 100;
        for (int j = 0; j<findAmtI; j++) {
            printf("%d, ", moves[j]);
            if (moves[j] < min) {
                min = moves[j];
            }
        }
        printf("Case #%d: %d", i+1, min);
    }
}

int count = 0;
static const int dirs [4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
static int findFloorCount(int x, int y, char **house, int w, int h) {
    for (int i = 0; i<4; i++) {
        int ty = y + dirs[i][CORD_Y];
        int tx = x + dirs[i][CORD_X];

        if (ty >= 0 && ty < h && tx >= 0 && tx < w) {
            char content = house[ty][tx];
            if (content != '#' && content != 'T' && content != 'S') {
                house[ty][tx] = 'T';
                count++;
                findFloorCount(tx, ty, house, w, h);
            }
        }

    }
    return count;
}

static void flood() {
    int n;
    scanf("%d", &n);
    for (int i = 0 ;i <n; i++) {
        count = 0;
        int h, w;
        scanf("%d %d", &h, &w);
        char **house = calloc(h, sizeof(char*));
        int cords[h*w][2];
        int sCount = 0;
        for (int j = 0; j<h; j++) {
            house[j] = calloc(w, sizeof(char));
            for (int k = 0; k<w; k++) {
                scanf(" %c", &house[j][k]);
                if (house[j][k] == 'S') {
                    cords[sCount][CORD_Y] = j;
                    cords[sCount][CORD_X] = k;
                    sCount++;
                }
            }
            getchar();
        }
        int total= 0;
        for (int  j = 0; j<sCount; j++) {
            total += findFloorCount(cords[j][CORD_X], cords[j][CORD_Y], house,  w, h);
        }
        printf("Case #%d: %d\n", i+1, total);
        for (int j =0; j<h; j++) {
            free(house[j]);
        }
        free(house);
    }
}



int main(int argc, char *argv[]) {
    // recursion();
    // tillOne();
    // teamTrees();
    // pb();
    // probB();
    // problemB();
    // sumOfLeaves();
    // fiboString();
    // flood();
    desperateHorse();
}





