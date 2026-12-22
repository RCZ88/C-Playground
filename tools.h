//
// Created by clementzhao on 16/12/2026.
//
#pragma once

#include <stdbool.h>

#ifndef LEARN_ABC_SEARCHES_H
#define LEARN_ABC_SEARCHES_H

int linear_search(const int *arr, int target, int size);
int interpolation_search(const int *arr, int target, int size);
int binary_search(const int *arr, int target, int size);
void bubble_sort(int *arr, int size, bool asc);
void insertion_sort(int *arr, int size, bool asc);
void selection_sort(int *arr, int size, bool asc);

#endif //LEARN_ABC_SEARCHES_H
