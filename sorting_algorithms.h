#ifndef SORTING_ALGORITHMS_H
#define SORTING_ALGORITHMS_H

using namespace std;

struct SortStats
{
    long long comparations = 0, swaps = 0;
};

void bubbleSort(vector<int>& arr, SortStats& stats);
void selectionSort(vector<int>& arr,SortStats& stats);
void insertionSort(vector<int>& arr,SortStats& stats);
void mergeSort(vector<int>& arr,SortStats& stats);
void quickSort(vector<int>& arr,SortStats& stats);
void heapSort(vector<int>& arr,SortStats& stats);
void stdSortWrapper(vector<int>& arr, SortStats& stats);




#endif

