#include <iostream>

int* mergeArrays(int* arr1, int size1, int* arr2, int size2, int* resultSize) {
    int* result = new int[size1 + size2];

    for (int i = 0; i < size1; i++) {
        result[i] = arr1[i];
    }
    
    for(int i = 0; i < size2; i++) {
        result[size1 + i] = arr2[i];
    }

    *resultSize = size1 + size2;
    return result;
}

int main() {
    int arr1[] = {1,2,3};
    int arr2[] = {4,5,6};
    
    int size1 = sizeof(arr1) / sizeof(arr1[0]);
    int size2 = sizeof(arr2) / sizeof(arr2[0]);

    int resultSize = 0;
    
    int* mergedArray = mergeArrays(arr1, size1, arr2, size2, &resultSize);
    
    for(int i = 0; i < resultSize; i++) {
        std::cout << mergedArray[i] << ' ';
    }

    delete[] mergedArray;
    
    return 0;
}