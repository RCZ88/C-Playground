//
// Created by clementzhao on 09/12/2026.
//


#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printArr(int *arr, int len) {
    for (int i =0 ; i<len; i++) {
        printf("%d  ", arr[i]);
    }
    printf("\n");
}

int *quickSort(int *arr, const int low, const int high) {
    if (low >= high) {
        return arr;
    }
    int len = high - low +1;
    if (len <= 1) {
        return arr;
    }
    int index = rand() % len + low;
    printf("Index: %d\n", index);
    int val = arr[index];



    int l_i = 0;
    int r_i = len-1;
    int center = index;
    int temp[len];

    for (int i = low; i <=high; i++) {
        printf("l: %d | r: %d | c: %d\n", l_i, r_i, center);
        if (arr[i] < val) {
            // swap(arr+i, );
            temp[l_i++] = arr[i];
            continue;
        }
        if (arr[i] > val) {
            temp[r_i--] = arr[i];
        }
    }
    for (int i = l_i; i<=r_i; i++) {
        temp[i] = val;
    }

    printArr(temp, len);
    for (int i = 0; i<len; i++) {
        arr[low+i] = temp[i];
    }
    // printf("\n");
    quickSort(arr, 0, l_i-1);
    quickSort(arr, r_i+1, len-1);
    return arr;
}


int main(int argc, char *argv[]) {
    srand(time(NULL));
    int arr[] = {4,2,5,9,5,6,2};
    int len = 7;
    printArr(arr, len);
    int *result = quickSort(arr, 0, len-1);

    printf("Sorted array:\n");
    printArr(result, 7);

}

