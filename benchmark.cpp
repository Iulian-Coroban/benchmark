#include <bits/stdc++.h>
#include "benchmark.h"
#include "sorting_algorithms.h"

using namespace std;
using namespace chrono;


vector<int> loadDataset(const string& filename)
{
    ifstream fin(filename);
    if(!fin.is_open())
    {
        throw runtime_error("Could not open file: " + filename);
    }

    vector<int> data;
    int value;

    while(fin >> value)
    {
        data.push_back(value);
    }

    fin.close();
    return data;
}


bool isSortedCorrectly(const vector<int>& v)
{
    for(int i = 1; i < v.size(); i++)
    {
        if(v[i] < v[i - 1]) return false;
    }
    return true;
}


int extractSizeFromFilename(const string& filename)
{
    string number = "";
    for (char c : filename)
    {
        if(isdigit(c))
        {
            number += c;
        }
    }

    return stoi(number);
}


void runBenchmarks() {

    map<string, function<void(vector<int>&, SortStats&)>> algorithms = {
        {"Bubble", bubbleSort},
        {"Selection", selectionSort},
        {"Insertion", insertionSort},
        {"Merge", mergeSort},
        {"Quick", quickSort},
        {"Heap", heapSort},
        {"StdSort", stdSortWrapper}
    };

    vector<string> datasetFiles = {
        "datasetFiles/Combinations_of_ascending_and_descending_two_sub_arrays-input1000.txt",
        "datasetFiles/Combinations_of_ascending_and_descending_two_sub_arrays-input-10000.txt",
        "datasetFiles/Combinations_of_ascending_and_descending_two_sub_arrays-input20000.txt",
        "datasetFiles/Combinations_of_ascending_and_descending_two_sub_arrays-input50000.txt",
        "datasetFiles/Combinations_of_ascending_and_descending_two_sub_arrays-input100000.txt",
        "datasetFiles/Combinations_of_ascending_and_descending_two_sub_arrays-input125000.txt",
        "datasetFiles/Combinations_of_ascending_and_descending_two_sub_arrays-input250000.txt",
        "datasetFiles/Combinations_of_ascending_and_descending_two_sub_arrays-input1000000.txt",
        "datasetFiles/random_100.txt",
        "datasetFiles/random_1000.txt",
        "datasetFiles/random_10000.txt",
        "datasetFiles/random_100000.txt",
        "datasetFiles/random_1000000.txt",
        "datasetFiles/sorted_100.txt",
        "datasetFiles/sorted_1000.txt",
        "datasetFiles/sorted_10000.txt",
        "datasetFiles/sorted_100000.txt",
        "datasetFiles/sorted_1000000.txt",
        "datasetFiles/reversed_100.txt",
        "datasetFiles/reversed_1000.txt",
        "datasetFiles/reversed_10000.txt",
        "datasetFiles/reversed_100000.txt",
        "datasetFiles/reversed_1000000.txt",
        "datasetFiles/nearly_sorted_100.txt",
        "datasetFiles/nearly_sorted_1000.txt",
        "datasetFiles/nearly_sorted_10000.txt",
        "datasetFiles/nearly_sorted_100000.txt",
        "datasetFiles/nearly_sorted_1000000.txt",
        "datasetFiles/duplicates_100.txt",
        "datasetFiles/duplicates_1000.txt",
        "datasetFiles/duplicates_10000.txt",
        "datasetFiles/duplicates_100000.txt",
        "datasetFiles/duplicates_1000000.txt"
    };

    int runs = 5;
    ofstream fout("results.csv");
    fout << "algorithm,dataset,n,run,time_ms,comparations,swaps\n";

    for (const string& file : datasetFiles)
    {

        cout << "\nLoading dataset: " << file << "...\n";
        vector<int> originalData = loadDataset(file);
        int n = originalData.size();

        for(auto& [algName, algFunc] : algorithms)
        {
 
            if((algName == "Bubble" || algName == "Selection" || algName == "Insertion") && n > 50000)
            {
                cout << "Skipping " << algName << " for n=" << n << "\n";
                continue;
            }

            for (int run = 1; run <= runs; run++)
            {
                vector<int> arr = originalData;
                SortStats stats;
                auto start = high_resolution_clock::now();
                algFunc(arr, stats);
                auto end = high_resolution_clock::now();
                double timeMs = duration<double, milli>(end - start).count();

                if (!isSortedCorrectly(arr))
                {
                    cerr << "ERROR: " << algName<< " failed on " << file << "\n";
                }

                fout
                    << algName << ","
                    << file << ","
                    << n << ","
                    << run << ","
                    << timeMs << ","
                    << stats.comparations << ","
                    << stats.swaps << "\n";

                cout
                    << algName
                    << " | n=" << n
                    << " | run=" << run
                    << " | " << timeMs
                    << " ms\n";
            }
        }
    }

    fout.close();
    cout << "\nBenchmark complete. Results saved in results.csv\n";
}