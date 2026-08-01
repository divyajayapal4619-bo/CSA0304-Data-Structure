#include <stdio.h>

#define MAX 5

int stack[MAX];
int top = -1;

int pop()
{
    if(top == -1)
    {
        printf("Underflow");
        return -1;
    }

    return stack[top--];
}

int main()
{
    pop();

    return 0;
}
