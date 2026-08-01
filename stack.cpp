#include <stdio.h>
#define MAX 10

int main()
{
    int stack[MAX], top = -1;
    int n, i, choice, item;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    printf("Enter the stack elements:\n");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &stack[i]);
        top++;
    }

    do
    {
        printf("\n\n1. Push");
        printf("\n2. Pop");
        printf("\n3. Display");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                if(top == MAX - 1)
                {
                    printf("Stack Overflow");
                }
                else
                {
                    printf("Enter the element to push: ");
                    scanf("%d", &item);
                    top++;
                    stack[top] = item;
                    printf("%d inserted successfully.", item);
                }
                break;

            case 2:
                if(top == -1)
                {
                    printf("Stack Underflow");
                }
                else
                {
                    printf("Deleted element = %d", stack[top]);
                    top--;
                }
                break;

            case 3:
                if(top == -1)
                {
                    printf("Stack is Empty");
                }
                else
                {
                    printf("Stack Elements:\n");
                    for(i = top; i >= 0; i--)
                    {
                        printf("%d ", stack[i]);
                    }
                }
                break;

            case 4:
                printf("Program Ended");
                break;

            default:
                printf("Invalid Choice");
        }

    } while(choice != 4);

    return 0;
}
