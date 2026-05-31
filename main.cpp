#include <iostream>
#include <vector>
#include <chrono>
#include <random>

using namespace std;

// Struktura rikiavimo statistikai saugoti
struct SortStats {
    long long comparisons = 0; // palyginimu skaicius
    long long swaps = 0;       // sukeitimai (arba stumdymai)
};

// ---------------------------
// INSERTION SORT ALGORITMAS
// ---------------------------
void insertionSort(vector<int>& arr, SortStats& stats) {
    int n = arr.size();

    // Einame per masyva nuo antro elemento
    for (int i = 1; i < n; i++) {
        int key = arr[i];   // elementas, kuri reikia iterpti
        int j = i - 1;

        // Stumdome elementus i desine, kol randame vieta key
        while (j >= 0) {
            stats.comparisons++; // skaiciuojame palyginima arr[j] > key

            if (arr[j] > key) {
                arr[j + 1] = arr[j]; // stumdymas i desine
                stats.swaps++;       // skaiciuojame kaip sukeitima
                j--;
            } else {
                break; // jei vieta rasta, nutraukiame cikla
            }
        }

        // Iterpiame elementa i jo vieta
        arr[j + 1] = key;
    }
}

// ---------------------------
// MERGE FUNKCIJA MERGE SORT ALGORITMUI
// ---------------------------
void mergeArrays(vector<int>& arr, int left, int mid, int right, SortStats& stats) {
    int n1 = mid - left + 1; // kaires dalies dydis
    int n2 = right - mid;    // desines dalies dydis

    vector<int> L(n1), R(n2);

    // Kopijuojame duomenis i laikinas masyvo dalis
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];

    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    // Suliejame dvi surikiuotas dalis i viena
    while (i < n1 && j < n2) {
        stats.comparisons++; // skaiciuojame palyginima L[i] <= R[j]

        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Kopijuojame likusius elementus is kaires dalies
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Kopijuojame likusius elementus is desines dalies
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// ---------------------------
// MERGE SORT (REKURSINIS)
// ---------------------------
void mergeSort(vector<int>& arr, int left, int right, SortStats& stats) {
    if (left >= right) return; // bazinis atvejis: vienas elementas

    int mid = left + (right - left) / 2;

    // Rikiuojame kaire dali
    mergeSort(arr, left, mid, stats);

    // Rikiuojame desine dali
    mergeSort(arr, mid + 1, right, stats);

    // Suliejame dvi surikiuotas dalis
    mergeArrays(arr, left, mid, right, stats);
}

// ---------------------------
// PAGRINDINE PROGRAMA
// ---------------------------
int main() {
    const int N = 10000; // elementu kiekis

    // Atsitiktiniu skaiciu generatorius
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(0, 100000);

    // Generuojame pradine masyvo versija
    vector<int> original;
    original.reserve(N);

    for (int i = 0; i < N; i++) {
        original.push_back(dist(gen));
    }

    // Kopijos abiem algoritmams
    vector<int> arrInsertion = original;
    vector<int> arrMerge = original;

    SortStats statsInsertion;
    SortStats statsMerge;

    // Matuojame Insertion Sort laika
    auto startInsertion = chrono::high_resolution_clock::now();
    insertionSort(arrInsertion, statsInsertion);
    auto endInsertion = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> durationInsertion = endInsertion - startInsertion;

    // Matuojame Merge Sort laika
    auto startMerge = chrono::high_resolution_clock::now();
    mergeSort(arrMerge, 0, arrMerge.size() - 1, statsMerge);
    auto endMerge = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> durationMerge = endMerge - startMerge;

    // Isvedame rezultatus
    cout << "Insertion Sort rezultatai:\n";
    cout << "Laikas: " << durationInsertion.count() << " ms\n";
    cout << "Palyginimu: " << statsInsertion.comparisons << "\n";
    cout << "Sukeitimu (stumdymu): " << statsInsertion.swaps << "\n\n";

    cout << "Merge Sort rezultatai:\n";
    cout << "Laikas: " << durationMerge.count() << " ms\n";
    cout << "Palyginimu: " << statsMerge.comparisons << "\n";
    cout << "Sukeitimu: " << statsMerge.swaps << " (nenaudojami)\n";

    return 0;
}
