//Write a program to implement Queue Data Structure (Linked List implementation). Display the appropriate messages in case of exceptions. Program should have options to add, remove and display elements of the queue.

#include<stdlib.h>
#include<stdio.h>
#include<stdbool.h>

struct node {
    int data;
    struct node* link;
};

struct node* create() {
    struct node* head = (struct node*)malloc(sizeof(struct node));
    head->data = -1;
    head->link = NULL;
    return head;
}

bool empty(struct node* head) {
    return (head->link == NULL);
}

void enqueue(struct node* head, int item) {
    struct node* newnode = (struct node*)malloc(sizeof(struct node));
    newnode->data = item;
    struct node* next = head->link;
    head->link = newnode;    
    newnode->link = next;
} 

int dequeue(struct node* head) {
    if(empty(head)) {
        printf("queue underflow.\n");
        return -1;
    }
    struct node* ptr = head;
    while(ptr->link->link != NULL) {
        ptr = ptr->link;
    }
    struct node* del = ptr->link;
    ptr->link = NULL;
    int deleted = del->data;
    free(del);
    return deleted;
}

void liberate(struct node* head) {
    struct node* ptr = head;
    struct node* next;
    while(ptr!=NULL) {
        next = ptr->link;
        free(ptr);
        ptr = next;
    }
}

void display(struct node* head) {
    struct node* ptr = head->link;
    while(ptr!=NULL) {
        printf(" %d", ptr->data);
        ptr = ptr->link;
    }
}

int main(void) {
    struct node* head = create();
    printf("1. Enqueue\n2. Dequeue\n3. Display\n4. Exit\n");
    while(true) {
        int choice, ele;
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                printf("Enter the element: ");
                scanf("%d", &ele);
                enqueue(head, ele);
                break;
            case 2:
                int dq = dequeue(head);
                printf("Dequeued element: %d\n", dq);
                break;
            case 3:
                printf("Queue contents: ");
                display(head);
                printf("\n");
                break;                
            case 4:
                printf("Exiting...");
                liberate(head);
                exit(0);
            default:
                printf("Invalid choice. Please try again. ");
        }
    }
}