//Write a program to demonstrate round robin processor scheduling using circular queue (array implementation) with suitable inputs. Program should have options to add, remove and display elements of the queue.

#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

typedef struct{
    int* q;
    int f;
    int r;
    int max;
    int count;
}QUEUE;

QUEUE* create(int size) {
    QUEUE* queue = (QUEUE*)malloc(sizeof(QUEUE));
    queue->f = 0;
    queue->r = -1;
    queue->max = size;
    queue->count = 0;
    queue->q = (int*)malloc(queue->max*sizeof(int));
    return queue;
}

bool empty(QUEUE* queue) {
    return (queue->count == 0);
}

bool full(QUEUE* queue) {
    return (queue->count == queue->max);
}

void enqueue(QUEUE* queue, int item){
    if(full(queue)) {
        printf("overflow.\n");
        return;
    }
    queue->r = (queue->r+1)%queue->max;
    queue->q[queue->r] = item;
    queue->count++;
}

int dequeue(QUEUE* queue) {
    if(empty(queue)) {
        printf("underflow.\n");
        return -1;
    }
    int dequeued = queue->q[queue->f%queue->max];
    queue->f = (queue->f+1)%queue->max;
    queue->count--;
    return dequeued;
}
    
void display(QUEUE* queue) {
    if(empty(queue)) {
        printf("underflow.\n");
        return;
    }
    printf("Queue processes: ");
    for(int i = 0; i < queue->count; i++) {
        printf(" %d", queue->q[(i+queue->f)%queue->max]);
    }
    printf("\n");
}

void liberate(QUEUE* queue) {
    free(queue->q);
    free(queue);
}

int main(void) {
    int n;
    printf("Enter the size of the process queue: ");
    scanf("%d", &n);
    QUEUE* queue = create(n);
    printf("QUEUE MENU\n1. Enqueue process\n2. Dequeue process\n3. Display processes in queue\n4. Exit\n");
    while(1){
        printf("Enter your choice: ");
        char choice;
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                int item;
                printf("Enter the process ID: ");
                scanf("%d", &item);
                enqueue(queue, item);
                break;
            case 2:
                printf("Dequeued process ID: %d\n", dequeue(queue));
                break;
            case 3:
                display(queue);
                break;
            case 4:
                printf("Exiting process queue...\n");
                liberate(queue);
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
        
    }
}