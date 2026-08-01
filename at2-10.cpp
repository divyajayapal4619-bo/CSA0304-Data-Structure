#include <stdio.h>

#define SIZE 5

int queue[SIZE];
int front = -1, rear = -1;

void enqueue(int item)
{
    if((rear + 1) % SIZE == front)
    {
        printf("Queue Full");
        return;
    }

    if(front == -1)
    {
        front = 0;
    }

    rear = (rear + 1) % SIZE;
    queue[rear] = item;

    printf("Inserted: %d", item);
}

int main()
{
    enqueue(10);

    return 0;
}
