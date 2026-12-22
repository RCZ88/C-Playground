//
// Created by clementzhao on 14/12/2026.
//


#include "tools.h"


int linear_search(const int *arr, int target, int size) {
    for (int i = 0; i<size; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

unsigned int getPos(const int *arr, const unsigned int x, const unsigned int low, const unsigned int high) {
    return low + (x-arr[low]) * (high - low)/(arr[high]-arr[low]);
}

int interpolation_search(const int *arr, int target, int size) {
    unsigned int high = size-1;
    unsigned int low = 0;
    while (low < high) {
        unsigned int pos = getPos(arr, target, low, high);
        if (arr[pos] < target) {
            low = pos + 1;
        }else if (arr[pos] > target) {
            high = pos - 1;
        }else {
            return (int)pos;
        }
    }
    return -1;
}


int binary_search(const int *arr, const int target, const int size) {
    int high = size-1;
    int low = 0;
    while (low < high) {
        int mid = (low + high) / 2;
        if (arr[mid] == target) {
            return mid;
        }
        if (arr[mid] < target) {
            low = mid + 1;
            continue;
        }
        high = mid-1;
    }
    return -1;
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int *arr, const int size, const bool asc) {
    for (int i = 0; i<size; i++) {
        for (int j  = 0; j<size-i-1; j++) {
            int *a = &arr[j];
            int *b = &arr[j+1];
            if (asc) {
                if (*a > *b) {swap(a,b);}
                continue;
            }
            if (*a < *b) { swap(a,b);}
        }
    }
}

void selection_sort(int *arr, const int size, const bool asc) {
    for (int i = 0; i<size-1; i++) {
        int m = arr[i];
        int m_idx = i;
        for (int j = i+1; j<size; j++) {
            int n = arr[j];
            if (asc) {
                if (m < n) {
                    m_idx = j;
                }
                continue;
            }
            if (m > n) { m_idx = j; }
        }
        if (m_idx != i) {
            swap(&arr[i], &arr[m_idx]);
        }
    }
}

void insertion_sort(int *arr, const int size, const bool asc) {
    if (size == 1) {
        return;
    }
    for (int i = 1; i<size-1; i++) {
        if (asc) {
            while (arr[i-1] > arr[i]) {
                swap(&arr[i], &arr[i-1]);
            }
            continue;
        }
        while (arr[i-1] < arr[i]) {
            swap(&arr[i], &arr[i-1]);
        }

    }
}