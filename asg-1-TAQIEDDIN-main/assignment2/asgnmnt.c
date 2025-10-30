// Ad: TAQI EDDINE
// Soyad: EL MAMOUNI
// Okul No: 212503517
// Sınıf: 4 
// Öğrenim Türü (Örgün/İkinci Öğretim): 1 örgün

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000

//Insertion Sort
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Merge Sort 
void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

//  Quick Sort 
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return (i + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

//Zaman Ölçüm Fonksiyonları

//(ör: insertionSort)
void findTime(void (*sortFunc)(int[], int), int arr[], int n, const char *name) {
    int *copy = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) copy[i] = arr[i];

    clock_t start = clock();
    sortFunc(copy, n);
    clock_t end = clock();

    double time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("%s süresi: %.6f saniye\n", name, time_used);

    free(copy);
}

//(ör: quickSort)
void findTimeQuick(void (*sortFunc)(int[], int, int), int arr[], int n, const char *name) {
    int *copy = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) copy[i] = arr[i];

    clock_t start = clock();
    sortFunc(copy, 0, n - 1);
    clock_t end = clock();

    double time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("%s süresi: %.6f saniye\n", name, time_used);

    free(copy);
}

// (ör: mergeSort);;;
void findTimeMerge(void (*sortFunc)(int[], int, int), int arr[], int n, const char *name) {
    int *copy = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) copy[i] = arr[i];

    clock_t start = clock();
    sortFunc(copy, 0, n - 1);
    clock_t end = clock();

    double time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("%s süresi: %.6f saniye\n", name, time_used);

    free(copy);
}

int main() {
    srand(time(NULL));
    int arr[SIZE];

    // Rastgele sayı üretimi
    for (int i = 0; i < SIZE; i++)
        arr[i] = rand() % 10000 + 1;

    printf("Rastgele 1000 elemanlı dizi oluşturuldu.\n\n");

    // Zaman ölçümleri
    findTime(insertionSort, arr, SIZE, "Insertion Sort");
    findTimeQuick(quickSort, arr, SIZE, "Quick Sort");
    findTimeMerge(mergeSort, arr, SIZE, "Merge Sort");

    return 0;
}