// Adaptive Sorting Algorithm

#include <bits/stdc++.h>
using namespace std;

// ---------- Utility: Print Array ----------
void printArray(vector<int>& arr) {
    for (int x : arr) cout << x << " ";
    cout << endl;
}

// ---------- Check if nearly sorted ----------
bool isNearlySorted(vector<int>& arr) {
    int count = 0;
    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] < arr[i - 1]) count++;
    }
    return count <= arr.size() * 0.1; // 10% disorder
}

// ---------- Insertion Sort ----------
void insertionSort(vector<int>& arr) {
    for (int i = 1; i < arr.size(); i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// ---------- Merge Sort ----------
void merge(vector<int>& arr, int l, int m, int r) {
    vector<int> left(arr.begin() + l, arr.begin() + m + 1);
    vector<int> right(arr.begin() + m + 1, arr.begin() + r + 1);

    int i = 0, j = 0, k = l;

    while (i < left.size() && j < right.size()) {
        if (left[i] <= right[j])
            arr[k++] = left[i++];
        else
            arr[k++] = right[j++];
    }

    while (i < left.size()) arr[k++] = left[i++];
    while (j < right.size()) arr[k++] = right[j++];
}

void mergeSort(vector<int>& arr, int l, int r) {
    if (l >= r) return;
    int m = (l + r) / 2;
    mergeSort(arr, l, m);
    mergeSort(arr, m + 1, r);
    merge(arr, l, m, r);
}

// ---------- Quick Sort ----------
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// ---------- Adaptive Sort ----------
void adaptiveSort(vector<int>& arr) {
    vector<int> temp = arr;

    cout << "\nAnalyzing array...\n";

    auto start = chrono::high_resolution_clock::now();

    if (arr.size() <= 20) {
        cout << "Using Insertion Sort (Small size)\n";
        insertionSort(temp);
    }
    else if (isNearlySorted(arr)) {
        cout << "Using Insertion Sort (Nearly Sorted)\n";
        insertionSort(temp);
    }
    else if (arr.size() > 1000) {
        cout << "Using Merge Sort (Large data)\n";
        mergeSort(temp, 0, temp.size() - 1);
    }
    else {
        cout << "Using Quick Sort (General case)\n";
        quickSort(temp, 0, temp.size() - 1);
    }

    auto end = chrono::high_resolution_clock::now();
    double duration = chrono::duration<double, milli>(end - start).count();

    cout << "\nSorted Array:\n";
    printArray(temp);

    cout << "\nTime taken: " << duration << " ms\n";
}

// ---------- Main ----------
int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) cin >> arr[i];

    adaptiveSort(arr);

    return 0;
}