#include <stdio.h>

#define MAX 5

int stack[MAX];
int top = -1;

void push(int data)
{
    if(top == MAX - 1)
    {
        printf("Stack Overflow");
    }
    else
    {
        stack[++top] = data;
    }
}

int main()
{
    push(10);
    push(20);

    printf("Top element: %d", stack[top]);

    return 0;
}
