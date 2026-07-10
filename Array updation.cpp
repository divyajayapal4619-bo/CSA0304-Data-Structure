#include <stdio.h>

int main()
{
    int a[100], n, i, pos, value;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter array elements:\n");
    for(i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("Enter position to update (1-%d): ", n);
    scanf("%d", &pos);

    printf("Enter new value: ");
    scanf("%d", &value);

    a[pos - 1] = value;

    printf("Updated Array:\n");
    for(i = 0; i < n; i++)
        printf("%d ", a[i]);

    return 0;
}
