#include <stdio.h>

#define MAX 5

int stack[MAX] = {10, 20, 30};
int top = 2;

int pop()
{
    if(top == -1)
    {
        printf("Stack Underflow");
        return -1;
    }

    return stack[top--];
}

int main()
{
    printf("Popped element: %d", pop());

    return 0;
}
