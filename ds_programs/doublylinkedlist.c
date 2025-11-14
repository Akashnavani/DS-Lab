//Write a program to illustrate memory allocation to files based on their size using doubly linked list. Program must support the following operations on a doubly linked list. a. Inserting a node at rear b. Deleting a node from front c. Display

#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

struct node {
    int data;
    struct node* rlink;
    struct node* llink;
};

struct node* create(){
    struct node* head = (struct node*)malloc(sizeof(struct node));
    head->data = -1;
    head->rlink = NULL;
    head->llink = NULL;
    return head;
}

bool empty(struct node* head) {
    return (head->rlink == NULL);
}

void insert_tail(struct node* head, int item) {
    struct node* ptr = head;
    while(ptr->rlink!=NULL) {
        ptr = ptr->rlink;        
    }
    struct node* newnode = (struct node*)malloc(sizeof(struct node));
    newnode->data = item;
    ptr->rlink = newnode;
    newnode->llink = ptr;
    newnode->rlink = NULL;
}

int delete_head(struct node* head) {
    if(empty(head)) {
        printf("list is empty.\n");
        return -1;
    }
    struct node* del = head->rlink;
    struct node* next = del->rlink;
    if (next!=NULL) {        
        head->rlink = next;
        next->llink = head;
        int deleted = del->data;
        free(del);
        return deleted;
    }
    else {
        int deleted = del->data;
        free(del);
        head->rlink = NULL;
        return deleted;        
    }
}

void display(struct node* head) {
    if(empty(head)) {
        printf("list is empty.\n");
        return;
    }
    struct node* ptr = head->rlink;
    while(ptr!=NULL) {
        printf(" %d", ptr->data);
        ptr = ptr->rlink;
    }
}

void liberate(struct node* head) {
    struct node* ptr = head;
    struct node* next;
    while(ptr!=NULL) {
        next = ptr->rlink;
        free(ptr);
        ptr = next;
    }
}

int main() {
    struct node* head = create();
    int choice, item;

    do {
        printf("\n\n---- MENU ----\n");
        printf("1. Insert at rear\n");
        printf("2. Delete from front\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter the item to insert: ");
                scanf("%d", &item);
                insert_tail(head, item);
                printf("Item %d inserted at rear.\n", item);
                break;
            case 2:
                item = delete_head(head);
                if(item != -1)
                    printf("Item %d deleted from front.\n", item);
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
