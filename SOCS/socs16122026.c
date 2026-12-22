//
// Created by clementzhao on 16/12/2026.
//

#include <stdio.h>



int linear_search(const int *arr, int target, int size) {
    for (int i = 0; i<size; i++) {
        if (arr[i] == target) {
            return i+1;
        }
    }
    return -1;
}




int binary_search(const int *arr, const int target, const int size) {
    int high = size - 1;
    int low = 0;
    int result = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target) {
            result = mid + 1;
            high = mid -1;
        }

        if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return result;
}


void a() {
    int n, m;
    scanf("%d %d", &n, &m);

    int n_arr[n];
    int m_arr[m];
    int pos[m];
    for (int i = 0; i <n; i++) {
        scanf("%d", &n_arr[i]);
    }
    for (int i  =0 ; i<m; i++) {
        scanf("%d", &m_arr[i]);
        pos[i] = binary_search(n_arr, m_arr[i], n);

    }
    for (int i =0; i<m; i++) {
        printf("%d\n", pos[i]);
    }

}

#define CAP 1500000

long long binary_search_d(const long long *arr, long long target, int size) {
    int low = 0;
    int high = size - 1;
    int result = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] >= target) {
            result = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    return result;
}

void d() {
    static long long n[CAP];

    // Precompute square sums
    for (long long i = 0; i < CAP; i++) {
        long long a = i;
        long long b = i + 1;
        long long c = 2 * i + 1;

        // Divide by 2 before multiplication
        if (a % 2 == 0) {
            a /= 2;
        } else {
            b /= 2;
        }

        // Divide by 3 before multiplication
        if (a % 3 == 0) {
            a /= 3;
        } else if (b % 3 == 0) {
            b /= 3;
        } else {
            c /= 3;
        }

        n[i] = a * b * c;
    }

    int t;
    scanf("%d", &t);

    for (int i = 0; i < t; i++) {
        long long m;
        scanf("%lld", &m);

        long long pos = binary_search_d(n, m, CAP);

        printf("Case #%d: %lld\n", i + 1, pos);
    }
}

int main() {
    d();
}