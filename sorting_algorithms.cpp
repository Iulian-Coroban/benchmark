#include <bits/stdc++.h>
#include "sorting_algorithms.h"
using namespace std;

//Bubble Sort 
void bubbleSort(vector<int>& arr,SortStats& stats) {
    int n = arr.size();
    bool swapped;
  
    for (int i = 0; i < n - 1; i++) {
        swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            stats.comparations++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
                stats.swaps++;
            }
        }
      
        if (!swapped)
            break;
    }
}

//Selection Sort
void selectionSort(vector<int> &arr, SortStats& stats) {
    int n = arr.size();

    for (int i = 0; i < n - 1; ++i) {

        int min_idx = i;

        for (int j = i + 1; j < n; ++j) {
            stats.comparations++;
            if (arr[j] < arr[min_idx]) {

                min_idx = j; 
            }
        }

        swap(arr[i], arr[min_idx]);
        stats.swaps++;
    }
}


//Insertion Sort
void insertionSort(vector<int>& v, SortStats& stats) {
    int n = v.size();
    for (int i = 1; i < n; i++) {
        int key = v[i];
        int j = i - 1;

        while (j >= 0) {
            stats.comparations++;
            if (v[j] > key) {
                v[j + 1] = v[j];
                stats.swaps++;
                j--;
            } else {
                break;
            }
        }
        v[j + 1] = key;
    }
}


// Merge Sort
void merge(vector<int>& arr, int left, 
                     int mid, int right,SortStats& stats){
                         
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0;
    int k = left;

    while (i < n1 && j < n2) {
        stats.comparations++;
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
        stats.swaps++;
    }
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
        stats.swaps++;
    }
}


void mergeSortRecursive(vector<int>& arr, int left, int right, SortStats& stats){
    
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;
    mergeSortRecursive(arr, left, mid,stats);
    mergeSortRecursive(arr, mid + 1, right, stats);
    merge(arr, left, mid, right, stats);
}

void mergeSort(vector<int>& v, SortStats& stats) {
    mergeSortRecursive(v, 0, v.size() - 1, stats);
}

// Quick Sort

int partition(vector<int>& arr, int low, int high, SortStats& stats){

    int mid = low + (high - low) / 2;
    swap(arr[mid], arr[high]);

    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        
        stats.comparations++;
        
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
            stats.swaps++;
        }
    }
    
    swap(arr[i + 1], arr[high]);  
    stats.swaps++;
    return i + 1;
}


void quickSortRecursive(vector<int>& arr, int low, int high, SortStats& stats) {
  
    if (low < high) {
        int pi = partition(arr, low, high,stats);
        quickSortRecursive(arr, low, pi - 1, stats);
        quickSortRecursive(arr, pi + 1, high, stats);
    }
}

void quickSort(vector<int>& v, SortStats& stats) {
    quickSortRecursive(v, 0, v.size() - 1, stats);
}

//Heap Sort

void heapify(vector<int>& v, int n, int i, SortStats& stats) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n) {
        stats.comparations++;
        if (v[left] > v[largest]) largest = left;
    }

    if (right < n) {
        stats.comparations++;
        if (v[right] > v[largest]) largest = right;
    }

    if (largest != i) {
        swap(v[i], v[largest]);
        stats.swaps++;
        heapify(v, n, largest, stats);
    }
}

void heapSort(vector<int>& v, SortStats& stats) {
    int n = v.size();

    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(v, n, i, stats);

    for (int i = n - 1; i > 0; i--) {
        swap(v[0], v[i]);
        stats.swaps++;
        heapify(v, i, 0, stats);
    }
}

//std::sort din c++

void stdSortWrapper(vector<int>& arr, SortStats& stats)
{
    sort(arr.begin(), arr.end());
}