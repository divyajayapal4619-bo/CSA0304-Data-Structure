#include <stdio.h>

int binary(int a[], int low, int high, int key) {
    if(low > high)
        return -1;
    int mid = (low + high) / 2;
    if(a[mid] == key)
        return mid;
    if(key < a[mid])
        return binary(a, low, mid - 1, key);
    return binary(a, mid + 1, high, key);
}

int main() {
    int a[] = {10, 20, 30, 40, 50};
    int pos = binary(a, 0, 4, 20);

    if(pos != -1)
        printf("Element found at position %d", pos + 1);
    else
        printf("Element not found");

    return 0;
}
