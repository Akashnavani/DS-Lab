//Write a program to illustrate memory allocation to files based on their size using singly linked list. Program must support the following operations on a singly linked list. a. Inserting a node at front b. Deleting a node given the item c. display

//Write a program to illustrate memory allocation to files based on their size using singly linked list. Program must support the following operations on a singly linked list. a. Inserting a node at position b. Deleting a node from rear c. display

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

void insert_head(struct node* head, int item) {
    struct node* newnode = (struct node*)malloc(sizeof(struct node));
    newnode->data = item;
    struct node* next = head->link;
    head->link = newnode;    
    newnode->link = next;
} 

void insert_tail(struct node* head, int item) {
    struct node* ptr = head;
    while(ptr->link != NULL) {
        ptr = ptr->link;
    }
    struct node* newnode = (struct node*)malloc(sizeof(struct node));
    newnode->data = item;
    newnode->link = NULL;
    ptr->link = newnode;
}

void insert_pos(struct node* head, int item, int pos) {
    struct node* ptr = head;
    while(pos>0) {
        ptr = ptr->link;
        pos--;
    }
    struct node* next = ptr->link;
    struct node* newnode = (struct node*)malloc(sizeof(struct node));
    newnode->data = item;
    ptr->link = newnode;
    newnode->link = next;
}

void display(struct node* head) {
    struct node* ptr = head->link;
    while(ptr!=NULL) {
        printf(" %d", ptr->data);
        ptr = ptr->link;
    }
}

int list_length(struct node* head) {
    int length = 0;
    struct node* ptr = head->link;
    while(ptr!=NULL) {
        ptr = ptr->link;
        length++;
    }
    return length;
}

int delete_head(struct node* head) {
    if(empty(head)) {
        printf("list is empty.\n");
        return -1;
    }
    struct node* del = head->link;
    struct node* next = del->link;
    head->link = next;
    int deleted = del->data;
    free(del);
    return deleted;
}

int delete_tail(struct node* head) {
    if(empty(head)) {
        printf("list is empty.\n");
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

int delete_pos(struct node* head, int pos) {
    if(empty(head)) {
        printf("list is empty(struct node* )");
        return -1;
    }
    else if((pos > list_length(head)) || (pos < 0)) {
        printf("invalid position.\n");
        return -1;
    }
    struct node* ptr = head;
    while(pos>0) {
        ptr = ptr->link;
        pos--;
    }
    struct node* del = ptr->link;
    struct node* next = del->link;
    int deleted = del->data;
    ptr->link = next;
    free(del);
    return deleted;
}

void delete_item(struct node* head, int item) {
    struct node* ptr = head;
    while(ptr->link->data != item) {
        ptr = ptr->link;
        if(ptr->link == NULL) {
            printf("item not found.\n");
            return;
        }
    }
    struct node* del = ptr->link;
    struct node* next = del->link;
    ptr->link = next;
    int deleted = del->data;
    free(del);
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

int main(void) {
    struct node* head = create();
    printf("1. Insert at head\n2. Insert at tail\n3. Insert at given position\n4. Delete from head\n5. Delete from tail\n6. Delete at given position\n7. Delete given item\n8. Length of linked list\n9. Display given list\n10. Exit\n");
    while(true) {
        int choice, ele, pos, d;
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                printf("Enter the element to be inserted: ");
                scanf("%d", &ele);
                insert_head(head, ele);
                break;
            case 2:
                printf("Enter the element to be inserted: ");
                scanf("%d", &ele);
                insert_tail(head, ele);
                break;
            case 3: 
                printf("Enter the element to be inserted: ");
                scanf("%d", &ele);
                printf("Enter the position at which element is to be inserted: ");
                scanf("%d", &pos);
                insert_pos(head, ele, pos);
                break;
            case 4:
                d = delete_head(head);
                printf("Deleted element: %d\n", d);
                break;
            case 5:
                d = delete_tail(head);
                printf("Deleted element: %d\n", d);
                break;
            case 6:
                printf("Enter the position at which element is to be deleted: ");
                scanf("%d", &pos);
                d = delete_pos(head, pos);
                printf("Deleted element: %d\n", d);
                break;
            case 7:
                printf("Enter the element to be deleted: ");
                scanf("%d", &ele);
                delete_item(head, ele);
                break;
            case 8:
                printf("The length of the list is: %d\n", list_length(head));
                break;
            case 9:
                printf("List contents: ");
                display(head);
                printf("\n");
                break;
            case 10:
                printf("Exiting...");
                liberate(head);
                exit(0);
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}