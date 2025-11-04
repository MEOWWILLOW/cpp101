#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>
#include <iomanip>
#ifdef _WIN32
#include <windows.h>
void enableANSIColors() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}
#endif
using namespace std;

// Color codes
const string RESET  = "\033[0m";
const string RED    = "\033[31m";   // Bubble Sort
const string BLUE   = "\033[34m";   // Selection Sort
const string GREEN  = "\033[32m";   // Insertion Sort
const string YELLOW = "\033[33m";   // Quick Sort

// ---------------- Bubble Sort ----------------
int bubbleSort(vector<int> &arr) {
    int swaps = 0;
    int n = arr.size();
    cout << RED << "\n--- Bubble Sort Passes ---\n" << RESET;
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swaps++;
                swapped = true;
            }
        }
        cout << RED << "Pass " << setw(2) << i + 1 << ": " << RESET;
        for (int x : arr) cout << x << " ";
        cout << "\n";
        if (!swapped) break;
    }
    return swaps;
}

// ---------------- Selection Sort ----------------
int selectionSort(vector<int> &arr) {
    int swaps = 0, n = arr.size();
    cout << BLUE << "\n--- Selection Sort Passes ---\n" << RESET;
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[min_idx]) min_idx = j;
        if (min_idx != i) {
            swap(arr[i], arr[min_idx]);
            swaps++;
        }
        cout << BLUE << "Pass " << setw(2) << i + 1 << ": " << RESET;
        for (int x : arr) cout << x << " ";
        cout << "\n";
    }
    return swaps;
}

// ---------------- Insertion Sort ----------------
int insertionSort(vector<int> &arr) {
    int swaps = 0, n = arr.size();
    cout << GREEN << "\n--- Insertion Sort Passes ---\n" << RESET;
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            swaps++;
            j--;
        }
        arr[j + 1] = key;
        cout << GREEN << "Pass " << setw(2) << i << ": " << RESET;
        for (int x : arr) cout << x << " ";
        cout << "\n";
    }
    return swaps;
}

// ---------------- Quick Sort ----------------
int partition(vector<int> &arr, int low, int high, int &swaps, int depth = 0) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
            swaps++;
        }
    }
    swap(arr[i + 1], arr[high]);
    swaps++;
    cout << YELLOW << string(depth * 2, ' ')
         << "Partition (pivot=" << pivot << "): " << RESET;
    for (int x : arr) cout << x << " ";
    cout << "\n";
    return i + 1;
}

void quickSort(vector<int> &arr, int low, int high, int &swaps, int depth = 0) {
    if (low < high) {
        int pi = partition(arr, low, high, swaps, depth);
        quickSort(arr, low, pi - 1, swaps, depth + 1);
        quickSort(arr, pi + 1, high, swaps, depth + 1);
    }
}

// ---------------- Complexity Display ----------------
void displayComplexity(const string &algo, int swaps, int n, const string &color) {
    cout << color << "\n==============================\n";
    cout << " Algorithm: " << algo << "\n";
    cout << "==============================\n" << RESET;
    cout << "Total Swaps: " << swaps << "\n";

    if (algo == "Bubble Sort" || algo == "Insertion Sort") {
        int maxSwaps = n * (n - 1) / 2;
        if (swaps == 0)
            cout << "Time Complexity: Best Case O(n)\n";
        else if (swaps >= maxSwaps * 0.9)
            cout << "Time Complexity: Worst Case O(n^2)\n";
        else
            cout << "Time Complexity: Average Case O(n^2)\n";
        cout << "Space Complexity: O(1)\n";
    } else if (algo == "Selection Sort") {
        cout << "Time Complexity: O(n^2) (always)\n";
        cout << "Space Complexity: O(1)\n";
    } else if (algo == "Quick Sort") {
        double avgSwaps = n * log2(n);
        if (swaps <= avgSwaps * 1.5)
            cout << "Time Complexity: Average Case O(n log n)\n";
        else
            cout << "Time Complexity: Worst Case O(n^2)\n";
        cout << "Space Complexity: O(log n) average, O(n) worst\n";
    }
    cout << color << "==============================\n" << RESET;
}

// ---------------- Main ----------------
int main() {
#ifdef _WIN32
    enableANSIColors(); // Enable colored output in Windows 10+
#endif

    int choice, n;
    cout << "Select Sorting Algorithm:\n";
    cout << "1. Bubble Sort\n2. Selection Sort\n3. Insertion Sort\n4. Quick Sort\n";
    cout << "Enter choice: ";
    cin >> choice;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    int swaps = 0;
    auto start = chrono::high_resolution_clock::now();

    switch (choice) {
        case 1:
            swaps = bubbleSort(arr);
            displayComplexity("Bubble Sort", swaps, n, RED);
            break;
        case 2:
            swaps = selectionSort(arr);
            displayComplexity("Selection Sort", swaps, n, BLUE);
            break;
        case 3:
            swaps = insertionSort(arr);
            displayComplexity("Insertion Sort", swaps, n, GREEN);
            break;
        case 4:
            quickSort(arr, 0, n - 1, swaps);
            displayComplexity("Quick Sort", swaps, n, YELLOW);
            break;
        default:
            cout << "Invalid choice.\n";
            return 0;
    }

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;

    cout << "\nFinal Sorted Array: ";
    for (int x : arr) cout << x << " ";
    cout << "\nTime Taken: " << fixed << setprecision(6)
         << elapsed.count() << " seconds\n";
    cout << "==============================\n";
    return 0;
}
