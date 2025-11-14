//Write a program to illustrate memory allocation to files based on their size using circular linked list. Program must support the following operations on a circular linked list. a. Inserting a node at front b. Deleting a node from rear c. Display

#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

struct node {
    int data;
    struct node* link;
};

struct node* create() {
    struct node* head = (struct node*)malloc(sizeof(struct node));
    head->link = head;
    head->data = -1;
    return head;
}

bool empty(struct node* head) {
    return (head->link == head);
}

void insert_head(struct node* head, int item) {
    struct node* next = head->link;
    struct node* newnode = (struct node*)malloc(sizeof(struct node));
    newnode->data = item;
    newnode->link = next;
    head->link = newnode;
}

int delete_tail(struct node* head) {
    struct node* ptr = head;
    while(ptr->link->link != head) {
        ptr = ptr->link;
    }
    struct node* del = ptr->link;
    int deleted = del->data;
    free(del);
    ptr->link = head;
    return deleted;
}

void display(struct node* head) {
    if(empty(head)) {
        printf("list is empty.\n");
        return;
    }
    struct node* ptr = head->link;
    while(ptr->link != head->link) {
        printf(" %d", ptr->data);
        ptr = ptr->link;

    }
}

void liberate(struct node* head) {
    struct node* ptr = head->link;
    struct node* next;
    while(ptr!=head) {
        next = ptr->link;
        free(ptr);
        ptr = next;
    }
    free(head);
}

int main() {
    struct node* head = create();
    int choice, item;

    do {
        printf("\n\n---- MENU ----\n");
        printf("1. Insert at front\n");
        printf("2. Delete from rear\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter the item to insert: ");
                scanf("%d", &item);
                insert_head(head, item);
                printf("Item %d inserted at front.\n", item);
                break;
            case 2:
                item = delete_tail(head);
                if(item != -1)
                    printf("Item %d deleted from rear.\n", item);
                else
                    printf("List is empty.\n");
                break;
            case 3:
                printf("List contents: ");
                display(head);
                printf("\n");
                break;
            case 4:
                liberate(head);
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 4);

    return 0;
}
