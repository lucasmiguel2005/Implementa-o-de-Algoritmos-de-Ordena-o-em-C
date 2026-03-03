#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Protótipos das Funções
void bubbleSort(int arr[], int n);
void selectionSort(int arr[], int n);
void insertionSort(int arr[], int n);
void quickSort(int arr[], int low, int high);
void mergeSort(int arr[], int l, int r);
void merge(int arr[], int l, int m, int r);

// Funções Auxiliares
void printArray(int arr[], int size);
void copyArray(int source[], int dest[], int n);
void generateRandomArray(int arr[], int n);
void measurePerformance(void (*sortFunc)(int*, int), int arr[], int n, char* name);

int main() {
    int n;
    printf("Digite o tamanho do array para os testes: ");
    scanf("%d", &n);

    int *originalArr = (int*)malloc(n * sizeof(int));
    int *testArr = (int*)malloc(n * sizeof(int));
    
    generateRandomArray(originalArr, n);

    int opcao;
    do {
        printf("\n- MENU DE ORDENACAO -\n");
        printf("1. Bubble Sort\n");
        printf("2. Selection Sort\n");
        printf("3. Insertion Sort\n");
        printf("4. Quick Sort\n");
        printf("5. Merge Sort\n");
        printf("6. Executar todos e comparar\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        if (opcao >= 1 && opcao <= 6) {
            if (opcao == 6) {
                // Comparativo Geral
                copyArray(originalArr, testArr, n);
                measurePerformance(bubbleSort, testArr, n, "Bubble Sort");
                
                copyArray(originalArr, testArr, n);
                measurePerformance(selectionSort, testArr, n, "Selection Sort");
                
                copyArray(originalArr, testArr, n);
                measurePerformance(insertionSort, testArr, n, "Insertion Sort");
                
                // Quick e Merge precisam de wrappers ou chamadas diretas adaptadas
                copyArray(originalArr, testArr, n);
                clock_t start = clock();
                quickSort(testArr, 0, n - 1);
                double time_taken = ((double)(clock() - start)) / CLOCKS_PER_SEC;
                printf("Quick Sort: %f segundos\n", time_taken);

                copyArray(originalArr, testArr, n);
                start = clock();
                mergeSort(testArr, 0, n - 1);
                time_taken = ((double)(clock() - start)) / CLOCKS_PER_SEC;
                printf("Merge Sort: %f segundos\n", time_taken);
            } else {
                copyArray(originalArr, testArr, n);
                printf("\nArray original (primeiros 10): ");
                printArray(testArr, n > 10 ? 10 : n);

                clock_t start = clock();
                switch(opcao) {
                    case 1: bubbleSort(testArr, n); break;
                    case 2: selectionSort(testArr, n); break;
                    case 3: insertionSort(testArr, n); break;
                    case 4: quickSort(testArr, 0, n - 1); break;
                    case 5: mergeSort(testArr, 0, n - 1); break;
                }
                clock_t end = clock();

                printf("Array ordenado (primeiros 10): ");
                printArray(testArr, n > 10 ? 10 : n);
                printf("Tempo de execucao: %f segundos\n", (double)(end - start) / CLOCKS_PER_SEC);
            }
        }
    } while (opcao != 0);

    free(originalArr);
    free(testArr);
    return 0;
}

// IMPLEMENTACAO DOS ALGORITMOS

// 1. Bubble Sort: O(n^2) - Trocas adjacentes
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// 2. Selection Sort: O(n^2) - Busca o menor e coloca no inicio
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[min_idx]) min_idx = j;
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

// 3. Insertion Sort: O(n^2) - Constroi o array ordenado um elemento por vez
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// 4. Quick Sort: O(n log n) - Dividir para conquistar com Pivô
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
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

// 5. Merge Sort: O(n log n) - Divide recursivamente e mescla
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
    free(L); free(R);
}

void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

//  FUNCOES AUXILIARES 

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) printf("%d ", arr[i]);
    printf("\n");
}

void copyArray(int source[], int dest[], int n) {
    for (int i = 0; i < n; i++) dest[i] = source[i];
}

void generateRandomArray(int arr[], int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) arr[i] = rand() % 10000;
}

void measurePerformance(void (*sortFunc)(int*, int), int arr[], int n, char* name) {
    clock_t start = clock();
    sortFunc(arr, n);
    clock_t end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("%s: %f segundos\n", name, time_taken);
}
