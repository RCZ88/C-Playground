//
// Created by clementzhao on 04/11/2026.
//

#include <stdbool.h>
#include <stdio.h>


void printTrapezium(int s1, int s2) {
    if ((s2-s1) % 2 != 0) {
        printf("Invalid shape");
        return;
    }
    int height = (s2-s1)/2;
    for (int i = 0; i<height; i++) {
        for (int j = 0; j<height - i; j++) {
            printf(" ");
        }
        for (int j = 0; j<s1+2*i; j++) {
            printf("*");
        }
        printf("\n");
    }
}
int main(){
    int s1, s2;
    scanf("%d %d", &s1, &s2);
    printTrapezium(8, 20);
//     int testAmount;
//     scanf("%d", &testAmount);
//     for (int i = 0; i<testAmount; i++) {
//         int n;
//         scanf("%d", &n);
//         int checked[200] = {}; //{, true, false, false, true, }
//         for (int j = 0; j<200; j++) checked[j] = 0;
//         int numbers[n];
//         for (int j = 0 ; j<n; j++) {
//             scanf("%d", &numbers[j]);
//         }
//         int count = 0;
//         for (int j = 0; j<n; j++) {
//             if (checked[numbers[j]]){continue;}
//             checked[numbers[j]] = 1;
//             for (int k = 0; k<n; k++) {
//                 for (int l = 0; l<n; l++) {
//                     if (numbers[k] + numbers[l] == numbers[j]) {
//                         count++;
//                     }
//                 }
//             }
//         }
//     }
//
//
//     int n;
//     scanf("%d", &n);
//     int arr[n];
//     int index[n];
//
//     /*
//      *
//     *
// 5
// 0 1 2 3 4   A
// 1 2 3 4 5   B
//
// 5
// 4 3 2 1 0
// 1 2 3 4 5
//      */
//
//     // A - indexes.
//     for (int i = 0; i<n; i++) {
//         scanf("%d", &index[i]); // A_i
//     }
//
//     //1. Input B, directly use B.
//     for (int i = 0; i<n; i++) {
//         int number;
//         // masukin ke index ke brp
//         int insertAt = index[i];
//         scanf("%d", &number);
//         arr[insertAt] = number;
//         //to insert -> arrVarName[index] = maskinApa?
//         //
//         //= -> assign
//         //== checking true or false
//     }
//
//     for (int i = 0; i<n; i++) {
//         printf("%d", arr[i]);
//     }
//
//     printf("\n");
}
