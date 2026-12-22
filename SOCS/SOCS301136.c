//
// Created by clementzhao on 30/11/2026.
//

#include <stdbool.h>

#include <stdio.h>

#include <string.h>

void a() {
    FILE *fd;
    fd = fopen("testdata.in", "r");

    if (fd == NULL) {
        printf("CANT OPEN FILE!");
        return;
    }
    int count= 0 ;
    fscanf(fd, "%d", &count);
    for (int k = 0; k < count; k++) {
        char str[101];
        fscanf(fd, "%s", str);
        int size;
        fscanf(fd, "%d", &size);
        char from[size];
        char to[size];
        for (int i = 0; i<size; i++) {
            fscanf(fd, " %c %c", &from[i], &to[i]);
        }

        int countsTo[26];
        for (int i = 0; i<26; i++) {countsTo[i]=0;}
        for (int i = 0; i<size; i++) {
            for (int j  =0; j<strlen(str); j++) {
                if (str[j] == from[i]) {
                    countsTo[to[i]-'A']++;
                }
            }
        }
        for (int i = 0; i<26; i++) {
            if (countsTo[i]>0) {
                printf("%c %d\n", i + 'A', countsTo[i]);
            }
        }

    }
    fclose(fd);
}


void c() {

    typedef struct {
        char prodName[55];
        int amt;
        char type[10];
    }Stock;

    FILE *fd;
    fd = fopen("testdata.in", "r");
    if (fd == NULL) {
        printf("CANT OPEN FILE!");
    }

    int T;
    fscanf(fd, "%d\n", &T);
    for (int i = 0 ; i < T; i++) {
        Stock items[100];
        int i_ib = 0;
        int N;
        fscanf(fd, "%d\n", &N);
        for (int j = 0; j < N; j++) {
            Stock item;
            int matched = fscanf(fd, " %9[^#]#%54[^#]#%d%*[^\r\n]", item.type, item.prodName, &item.amt);
            if (matched != 3) {
                continue;
            }

            if (strcmp(item.type, "buy") == 0) {
                if (i_ib == 0) {
                    items[i_ib++] = item;
                    continue;
                }
                bool found = false;
                for (int k = 0; k < i_ib; k++) {
                    if (strcmp(item.prodName, items[k].prodName) == 0) {
                        items[k].amt += item.amt;
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    items[i_ib++] = item;
                }
            }else if (strcmp(item.type, "sell") == 0){
                bool found = false;
                for (int k = 0; k < i_ib; k++) {
                    if (strcmp(item.prodName, items[k].prodName) == 0) {
                        items[k].amt -= item.amt;
                        found = true;
                        break;
                    }
                }
                if (found) {
                    continue;
                }
                item.amt = -1 * item.amt;
                items[i_ib++] = item;
            }

        }
        printf("Case #%d:\n", i+1);
        for (int j = 0; j <i_ib; j++) {
            if (items[j].amt < 0) {
                printf("stock is not enough for product %s\n", items[j].prodName);
                continue;
            }
            printf("%s - %d\n", items[j].prodName, items[j].amt);
        }
    }
    fclose(fd);
}

int main(int argc, char *argv[]) {
    c();


}
