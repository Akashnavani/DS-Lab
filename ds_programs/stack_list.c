//Write a program to illustrate forward and backward surfing in the web browser using stack (Linked List implementation). Display the appropriate messages in case of exceptions. Program should have options to add, remove and display elements of the stack.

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

void push(struct node* head, int item) {
    struct node* ptr = head;
    while(ptr->link != NULL) {
        ptr = ptr->link;
    }
    struct node* newnode = (struct node*)malloc(sizeof(struct node));
    newnode->data = item;
    newnode->link = NULL;
    ptr->link = newnode;
}

int pop(struct node* head) {
    if(empty(head)) {
        printf("stack underflow.\n");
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

int peek(struct node* head) {
    if(empty(head)) {
        printf("stack underflow.\n");
        return -1;
    }
    struct node* ptr = head;
    while(ptr->link != NULL) {
        ptr = ptr->link;
    }
    return ptr->data;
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
    printf("1. Push element\n2. Pop element\n3. Peek stack\n4. Display stack\n5. Exit\n");
    while(true) {
        int choice;
        int ele;
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                printf("Enter the element: ");
                scanf("%d", &ele);
                push(head, ele);
                break;
            case 2:
                printf("Popped element: %d\n", pop(head));
                break;
            case 3:
                printf("Top element: %d\n", peek(head));
                break;
            case 4:
                printf("Stack elements: ");
                display(head);
                printf("\n");
                break;
            case 5:
                printf("Exiting...\n");
                liberate(head);
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}